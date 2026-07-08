#ifndef PANTALLA_H
#define PANTALLA_H
#include <Arduino.h>
void iniciarPantalla();
void mostrarEstadoWiFi(bool conectado);
void mostrarIP(String ip);
void mostrarBarraProgreso(int actual, int total);
void mostrarErrorWiFi();
void mostrarModoAnalogico(int frecuencia);

#endif
