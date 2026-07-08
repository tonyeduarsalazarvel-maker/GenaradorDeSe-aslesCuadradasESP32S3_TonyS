#ifndef IOT_H
#define IOT_H

// ============================================
//  iot.h
//  Declaracion de las funciones de conectividad
// ============================================

extern int frecuenciaActual;   // compartida con analogico.cpp

void conectarWiFi();
void atenderClientes();   // se llama en cada loop()

#endif
