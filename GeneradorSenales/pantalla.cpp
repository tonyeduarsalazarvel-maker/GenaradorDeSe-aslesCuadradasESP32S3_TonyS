#include "pantalla.h"
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define ANCHO_PANTALLA 128
#define ALTO_PANTALLA  32   // o 64, depende de tu modelo exacto
#define PIN_RESET     -1    // -1 = no usa pin de reset propio

Adafruit_SSD1306 pantalla(ANCHO_PANTALLA, ALTO_PANTALLA, &Wire, PIN_RESET);

// ============================================
//  iniciarPantalla
//  Configura la pantalla y la deja lista
// ============================================
void iniciarPantalla() {
    Wire.begin(8, 9);  // SDA = 8, SCL = 9

    pantalla.begin(SSD1306_SWITCHCAPVCC, 0x3C);  // 0x3C es la direccion I2C tipica
    pantalla.clearDisplay();
    pantalla.setTextSize(1);
    pantalla.setTextColor(SSD1306_WHITE);
}

// ============================================
//  mostrarEstadoWiFi
//  Dibuja "Wifi: ok" o "Wifi: --" en la primera linea.
//  Limpia la pantalla primero para borrar cualquier
//  barra de progreso o mensaje de error anterior.
// ============================================
void mostrarEstadoWiFi(bool conectado) {
    pantalla.clearDisplay();
    pantalla.setCursor(0, 0);
    pantalla.print("Wifi: ");
    pantalla.println(conectado ? "ok" : "--");
    pantalla.display();
}

// ============================================
//  mostrarIP
//  Dibuja la IP en la segunda linea
// ============================================
void mostrarIP(String ip) {
    pantalla.setCursor(0, 10);
    pantalla.print("IP: ");
    pantalla.println(ip);
    pantalla.display();
}

// ============================================
//  mostrarBarraProgreso
//  Animacion de carga mientras se intenta conectar
//  al WiFi. "actual" es el intento en curso y "total"
//  el maximo de intentos (WIFI_MAX_INTENTOS en config.h)
// ============================================
void mostrarBarraProgreso(int actual, int total) {
    pantalla.clearDisplay();

    pantalla.setCursor(0, 0);
    pantalla.println("Conectando WiFi...");

    const int margen = 4;
    const int alto = 8;
    int x = margen;
    int y = ALTO_PANTALLA - alto - 4;
    int ancho = ANCHO_PANTALLA - (margen * 2);

    // Marco de la barra
    pantalla.drawRect(x, y, ancho, alto, SSD1306_WHITE);

    // Relleno proporcional al progreso (evita division entre cero)
    if (total <= 0) total = 1;
    int anchoUtil = ancho - 2;
    int relleno = (long)anchoUtil * actual / total;
    relleno = constrain(relleno, 0, anchoUtil);

    if (relleno > 0) {
        pantalla.fillRect(x + 1, y + 1, relleno, alto - 2, SSD1306_WHITE);
    }

    pantalla.display();
}

// ============================================
//  mostrarErrorWiFi
//  Se muestra cuando no se logro conectar con la red
//  guardada; le indica al usuario que debe ingresar una
//  red nueva desde el Monitor Serial
// ============================================
void mostrarErrorWiFi() {
    pantalla.clearDisplay();
    pantalla.setCursor(0, 0);
    pantalla.println("Error al conectar");
    pantalla.setCursor(0, 12);
    pantalla.println("Ingrese nueva red");
    pantalla.setCursor(0, 22);
    pantalla.println("Ver Monitor Serial");
    pantalla.display();
}

// ============================================
//  mostrarModoAnalogico
//  Pantalla de respaldo cuando no hay WiFi: muestra
//  la frecuencia actual, controlada por el boton fisico
// ============================================
void mostrarModoAnalogico(int frecuencia) {
    pantalla.clearDisplay();
    pantalla.setCursor(0, 0);
    pantalla.println("Modo analogico");
    pantalla.setCursor(0, 12);
    pantalla.print("Frecuencia: ");
    pantalla.print(frecuencia);
    pantalla.println(" Hz");
    pantalla.setCursor(0, 22);
    pantalla.println("Boton = +5 Hz");
    pantalla.display();
}
