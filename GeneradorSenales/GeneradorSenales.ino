#include "config.h"
#include "senal.h"
#include "iot.h"
#include "pantalla.h"
#include "analogico.h"

void setup() {
    Serial.begin(115200);
    iniciarPantalla();
    iniciarSenal();
    iniciarBoton();
    conectarWiFi();
}

void loop() {
    atenderClientes();
}
