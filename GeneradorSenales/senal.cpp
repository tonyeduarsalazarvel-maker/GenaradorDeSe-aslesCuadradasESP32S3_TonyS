
#include "senal.h"
#include "config.h"
#include <Arduino.h>

#define RESOLUCION_BITS 14


static inline int duty50() { return (1 << RESOLUCION_BITS) / 2; }


void iniciarSenal() {
    int frecuenciaInicial = 3;


    ledcAttach(PIN_SENAL, frecuenciaInicial, RESOLUCION_BITS);
    ledcAttach(PIN_LED_INDICADOR, frecuenciaInicial, RESOLUCION_BITS);

 
    int d = duty50();
    ledcWrite(PIN_SENAL, d);
    ledcWrite(PIN_LED_INDICADOR, d);
}



void generarOnda(int frecuenciaHz) {
    if (frecuenciaHz <= 0) frecuenciaHz = 1;

    
    ledcChangeFrequency(PIN_SENAL, frecuenciaHz, RESOLUCION_BITS);
    ledcChangeFrequency(PIN_LED_INDICADOR, frecuenciaHz, RESOLUCION_BITS);

    
    int d = duty50();
    ledcWrite(PIN_SENAL, d);
    ledcWrite(PIN_LED_INDICADOR, d);
}