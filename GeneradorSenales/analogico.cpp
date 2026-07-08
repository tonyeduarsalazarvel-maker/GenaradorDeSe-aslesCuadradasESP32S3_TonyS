#include "analogico.h"
#include "config.h"
#include "senal.h"
#include "pantalla.h"
#include "iot.h"
#include <Arduino.h>

// ============================================
//  analogico.cpp
//  Cuando no hay WiFi disponible, el generador
//  sigue siendo utilizable: un boton fisico va
//  recorriendo un ciclo fijo de frecuencias
//  (ver FRECUENCIA_ANALOGICA_* en config.h)
// ============================================

// Estado para el antirrebote (debounce) del boton
static int lecturaAnterior = HIGH;
static int estadoEstable = HIGH;
static unsigned long ultimoCambio = 0;
const unsigned long REBOTE_MS = 50;

// ============================================
//  iniciarBoton
//  Configura el pin del boton con pull-up interno:
//  en reposo lee HIGH, presionado lee LOW
// ============================================
void iniciarBoton() {
    pinMode(PIN_BOTON, INPUT_PULLUP);
}

// ============================================
//  siguienteFrecuenciaAnalogica
//  Calcula el siguiente valor del ciclo fijo:
//  MIN -> MIN+PASO -> ... -> MAX -> MIN -> ...
// ============================================
static int siguienteFrecuenciaAnalogica(int actual) {
    int siguiente = actual + FRECUENCIA_ANALOGICA_PASO;
    if (siguiente > FRECUENCIA_ANALOGICA_MAX) {
        siguiente = FRECUENCIA_ANALOGICA_MIN;
    }
    return siguiente;
}

// ============================================
//  revisarBoton
//  Revisa (con antirrebote) si se presiono el boton.
//  Si es asi, avanza la frecuencia, la aplica a la
//  señal real (LEDC) y actualiza la OLED.
// ============================================
void revisarBoton() {
    int lectura = digitalRead(PIN_BOTON);

    // Cada vez que la lectura cruda cambia, reinicia el cronometro
    if (lectura != lecturaAnterior) {
        ultimoCambio = millis();
    }

    // Solo se acepta el cambio si se mantuvo estable mas de REBOTE_MS
    // (esto filtra el "rebote" mecanico del boton)
    if ((millis() - ultimoCambio) > REBOTE_MS && lectura != estadoEstable) {
        estadoEstable = lectura;

        if (estadoEstable == LOW) {   // boton presionado (pull-up: reposo = HIGH)
            frecuenciaActual = siguienteFrecuenciaAnalogica(frecuenciaActual);
            generarOnda(frecuenciaActual);
            mostrarModoAnalogico(frecuenciaActual);

            Serial.print("Modo analogico - Frecuencia: ");
            Serial.print(frecuenciaActual);
            Serial.println(" Hz");
        }
    }

    lecturaAnterior = lectura;
}
