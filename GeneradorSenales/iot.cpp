#include "iot.h"
#include "senal.h"
#include "config.h"
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include "pantalla.h" 
#include "pagina.h"
#include "analogico.h"

// El servidor escucha en el puerto 80 (el estandar para paginas web)
WebServer servidor(80);

// Almacenamiento persistente (NVS) para guardar el SSID/password
// entre reinicios, sin necesidad de tocar el codigo
Preferences preferencias;

// Variable que recuerda la frecuencia actual (la usan tanto la
// pagina web como el modo analogico por boton)
int frecuenciaActual = 3;

// Estado interno de la conexion
bool modoAnalogicoActivo = false;
bool servidorIniciado = false;

float calcularPeriodo(int frecuenciaHz) {
    if (frecuenciaHz == 0) return 0;
    return 1.0 / frecuenciaHz;
}
void paginaPrincipal() {
    float periodo = calcularPeriodo(frecuenciaActual);
    float vpp = VOLTAJE_MAXIMO - VOLTAJE_MINIMO;

    String html = String(PAGINA_HTML);
    html.replace("%FRECUENCIA%", String(frecuenciaActual));
    html.replace("%PERIODO%", String(periodo, 5));   // 5 decimales
    html.replace("%VMAX%", String(VOLTAJE_MAXIMO, 2));
    html.replace("%VMIN%", String(VOLTAJE_MINIMO, 2));
    html.replace("%VPP%", String(vpp, 2));

    servidor.send(200, "text/html", html);
}

// ============================================
//  cambiarFrecuencia
//  Se ejecuta cuando el usuario manda el formulario
//  Lee el nuevo valor y actualiza la señal de verdad
// ============================================
void cambiarFrecuencia() {
    if (servidor.hasArg("hz")) {
        frecuenciaActual = servidor.arg("hz").toInt();
        generarOnda(frecuenciaActual);
    }
    // Despues de cambiar, regresa a la pagina principal
    servidor.sendHeader("Location", "/");
    servidor.send(303);
}

void incrementarFrecuencia() {
    frecuenciaActual += 5;
    generarOnda(frecuenciaActual);
    servidor.send(200, "text/plain", String(frecuenciaActual));
}

void decrementarFrecuencia() {
    frecuenciaActual -= 5;
    if (frecuenciaActual < 3) {
        frecuenciaActual = 3;  // respeta el limite minimo del hardware
    }
    generarOnda(frecuenciaActual);
    servidor.send(200, "text/plain", String(frecuenciaActual));
}

// ============================================
//  iniciarServidor
//  Define que funcion ejecutar segun la ruta pedida.
//  Se llama UNA SOLA VEZ, la primera vez que se logra
//  conectar (ver activarModoConectado)
// ============================================
void iniciarServidor() {
    servidor.on("/", paginaPrincipal);
    servidor.on("/cambiar", cambiarFrecuencia);
    servidor.on("/incrementar", incrementarFrecuencia);
    servidor.on("/decrementar", decrementarFrecuencia);
    servidor.begin();
}

// ============================================
//  guardarCredenciales
//  Guarda el SSID y password en memoria no volatil (NVS)
//  para que sobrevivan reinicios y cortes de energia
// ============================================
void guardarCredenciales(const String &ssid, const String &password) {
    preferencias.begin("wifi", false);   // false = modo lectura/escritura
    preferencias.putString("ssid", ssid);
    preferencias.putString("pass", password);
    preferencias.end();
}

// ============================================
//  leerCredencialesGuardadas
//  La primera vez que el ESP32 arranca no hay nada guardado
//  todavia, asi que se usa como valor inicial el SSID/PASSWORD
//  definido en config.h
// ============================================
void leerCredencialesGuardadas(String &ssid, String &password) {
    preferencias.begin("wifi", true);    // true = solo lectura
    ssid = preferencias.getString("ssid", WIFI_SSID);
    password = preferencias.getString("pass", WIFI_PASSWORD);
    preferencias.end();
}

// ============================================
//  solicitarCredencialesPorSerial
//  Pausa la ejecucion hasta que el usuario escriba el SSID
//  y la password nuevos en el Monitor Serial.
//  IMPORTANTE: el Monitor Serial debe tener configurado el
//  final de linea en "Nueva linea" (o "Ambos NL y CR"), si
//  no el ESP32 nunca detecta donde termina cada dato.
// ============================================
void solicitarCredencialesPorSerial(String &ssid, String &password) {
    Serial.println();
    Serial.println("=== Configure una red WiFi nueva ===");

    do {
        Serial.println("Ingrese el SSID:");
        while (!Serial.available()) { delay(10); }
        ssid = Serial.readStringUntil('\n');
        ssid.trim();
    } while (ssid.length() == 0);

    Serial.println("Ingrese la contrasena:");
    while (!Serial.available()) { delay(10); }
    password = Serial.readStringUntil('\n');
    password.trim();

    guardarCredenciales(ssid, password);
    Serial.println("Credenciales guardadas. Probando conexion...");
}

// ============================================
//  intentarConectar
//  Intenta unirse a una red especifica, mostrando la barra
//  de progreso en la OLED mientras espera.
//  Devuelve true si logro conectarse.
// ============================================
bool intentarConectar(const String &ssid, const String &password) {
    Serial.print("Conectando a: ");
    Serial.println(ssid);

    WiFi.disconnect(true);
    delay(100);
    WiFi.begin(ssid.c_str(), password.c_str());

    int intentos = 0;
    while (WiFi.status() != WL_CONNECTED && intentos < WIFI_MAX_INTENTOS) {
        mostrarBarraProgreso(intentos, WIFI_MAX_INTENTOS);
        Serial.print(".");
        delay(WIFI_RETRASO_MS);
        intentos++;
    }
    Serial.println();

    return WiFi.status() == WL_CONNECTED;
}

// ============================================
//  mostrarConexionExitosa
//  Pantalla e informe por Serial una vez conectado,
//  recordando el comando para volver a cambiar de red
// ============================================
void mostrarConexionExitosa() {
    mostrarEstadoWiFi(true);
    mostrarIP(WiFi.localIP().toString());

    Serial.print("Conectado. IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("Escribe '");
    Serial.print(COMANDO_CAMBIAR_RED);
    Serial.println("' en el Monitor Serial para cambiar de red cuando quieras.");
}

// ============================================
//  activarModoConectado
//  Se llama la primera vez que hay conexion (ya sea al
//  arrancar o al recuperarse del modo analogico).
//  Arranca el servidor web solo la primera vez que hace falta.
// ============================================
void activarModoConectado() {
    modoAnalogicoActivo = false;

    if (!servidorIniciado) {
        iniciarServidor();
        servidorIniciado = true;
    }

    mostrarConexionExitosa();
}

// ============================================
//  activarModoAnalogico
//  Se llama cuando no se logro conectar dentro del tiempo
//  limite (ver WIFI_MAX_INTENTOS/WIFI_RETRASO_MS en config.h).
//  El generador se queda funcionando por boton fisico.
// ============================================
void activarModoAnalogico() {
    modoAnalogicoActivo = true;
    mostrarModoAnalogico(frecuenciaActual);

    Serial.println();
    Serial.println("No se pudo conectar. Entrando en modo analogico (control por boton).");
    Serial.print("Escribe '");
    Serial.print(COMANDO_CAMBIAR_RED);
    Serial.println("' en el Monitor Serial para intentar conectarte a otra red.");
}

// ============================================
//  solicitarYConectarNuevaRed
//  Pide una red por Serial y reintenta hasta lograr
//  conectarse. Funciona igual si se llama estando ya
//  conectado (para cambiar de red) o desde modo analogico
//  (para salir de el).
// ============================================
void solicitarYConectarNuevaRed() {
    String ssid, password;
    bool conectado = false;

    while (!conectado) {
        solicitarCredencialesPorSerial(ssid, password);
        conectado = intentarConectar(ssid, password);
        if (!conectado) {
            mostrarErrorWiFi();
        }
    }

    activarModoConectado();
}

// ============================================
//  conectarWiFi
//  Prueba con la ultima red guardada (o la de config.h si
//  todavia no hay ninguna guardada). Si no logra conectarse
//  a tiempo, entra en modo analogico en vez de quedarse
//  esperando una respuesta por Serial.
// ============================================
void conectarWiFi() {
    WiFi.mode(WIFI_STA);

    String ssid, password;
    leerCredencialesGuardadas(ssid, password);

    bool conectado = intentarConectar(ssid, password);

    if (conectado) {
        activarModoConectado();
    } else {
        activarModoAnalogico();
    }
}

// ============================================
//  revisarComandoSerial
//  Revisa (sin bloquear) si llego algo por el Monitor
//  Serial. Si el usuario escribe COMANDO_CAMBIAR_RED,
//  permite cambiar de red WiFi en cualquier momento --
//  estando conectado o en modo analogico.
// ============================================
void revisarComandoSerial() {
    if (!Serial.available()) return;

    String comando = Serial.readStringUntil('\n');
    comando.trim();
    comando.toLowerCase();

    if (comando == COMANDO_CAMBIAR_RED) {
        Serial.println();
        Serial.println("=== Cambio de red solicitado desde el Monitor Serial ===");
        solicitarYConectarNuevaRed();
    } else if (comando.length() > 0) {
        Serial.print("Comando no reconocido. Escribe '");
        Serial.print(COMANDO_CAMBIAR_RED);
        Serial.println("' para cambiar de red.");
    }
}

// ============================================
//  atenderClientes
//  Se llama en cada loop(). Si hay WiFi, atiende el
//  servidor web; si no, atiende el boton del modo
//  analogico. En ambos casos revisa el Monitor Serial.
// ============================================
void atenderClientes() {
    if (modoAnalogicoActivo) {
        revisarBoton();
    } else {
        servidor.handleClient();
    }
    revisarComandoSerial();
}
