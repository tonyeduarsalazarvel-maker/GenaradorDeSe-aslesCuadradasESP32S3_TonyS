#ifndef ANALOGICO_H
#define ANALOGICO_H

// ============================================
//  analogico.h
//  Modo de respaldo sin WiFi: controla la
//  frecuencia con un boton fisico en vez de
//  la pagina web
// ============================================

void iniciarBoton();
void revisarBoton();   // se llama en cada loop() mientras se esta en modo analogico

#endif
