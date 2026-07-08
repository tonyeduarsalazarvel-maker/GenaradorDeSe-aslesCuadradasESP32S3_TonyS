#ifndef CONFIG_H
#define CONFIG_H

#define VOLTAJE_MAXIMO 3.3
#define VOLTAJE_MINIMO 0.0

// --- Pines ---
// Salida principal de la señal cuadrada
#define PIN_SENAL 4
// Pin independiente para el LED de apoyo visual que replica la frecuencia
// Cambia este valor por el GPIO que prefieras en tu ESP32
#define PIN_LED_INDICADOR 2

// --- Boton fisico (modo analogico) ---
// Un lado del boton va a este pin, el otro lado va a GND
// (se usa la resistencia pull-up interna, no necesitas una externa)
// Cambia este valor por el GPIO que prefieras en tu ESP32
#define PIN_BOTON 5

// Rango de frecuencias que recorre el boton en modo analogico:
// arranca en MIN, sube de PASO en PASO, y al pasar MAX vuelve a MIN
#define FRECUENCIA_ANALOGICA_MIN  3
#define FRECUENCIA_ANALOGICA_MAX  18
#define FRECUENCIA_ANALOGICA_PASO 5

// --- Datos de conexion WiFi ---
// Estos valores se usan SOLO la primera vez que el ESP32 arranca,
// cuando todavia no hay ninguna red guardada en la memoria no volatil.
// Despues de eso, se usa la ultima red guardada (ya sea porque fallo
// la conexion, o porque se pidio un cambio manual por Serial).
#define WIFI_SSID     "MABEM16"
#define WIFI_PASSWORD "17115916"

// --- Reconexion WiFi ---
// Intentos antes de darse por vencido y entrar en modo analogico
#define WIFI_MAX_INTENTOS 40
// Espera entre cada intento, en milisegundos (40 x 500ms = 20s de espera)
#define WIFI_RETRASO_MS   500

// Palabra que se escribe en el Monitor Serial para cambiar de red
// WiFi en cualquier momento (funciona conectado o en modo analogico)
#define COMANDO_CAMBIAR_RED "wifi"

#endif
