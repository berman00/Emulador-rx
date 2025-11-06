#include <Arduino.h>
#include "Servo.h"

#include "DisplayNum.hpp"
#include "Boton.hpp"

#define PIN_SERVO A1
#define ANCHO_POR_DEFECTO_US 1500
#define NUM_X_SEG 10
#define TRH_TIEMPO_PRESIONADO 500
#define VAL_MAX_US 3000
#define VAL_MIN_US 0

volatile int16_t g_pulso_us = ANCHO_POR_DEFECTO_US;

Boton aumentar(BUTTON_1, true);
Boton reducir(BUTTON_2, true);

Servo servo;


void setup() {

    Display.init();

    // Para usar con bateria
    pinMode(15, OUTPUT);
    digitalWrite(15, HIGH);

    servo.attach(PIN_SERVO);

    Display.update(ANCHO_POR_DEFECTO_US);

}

void loop() {


    static int tiempo_prev;
    bool solicitud_update = false;


    // Botones pulsados 1 vez
    if (aumentar.fueSoltado() && g_pulso_us < VAL_MAX_US) {
        g_pulso_us++;
        solicitud_update = true;
    }
    else if (reducir.fueSoltado() && g_pulso_us > VAL_MIN_US) {
        g_pulso_us--;
        solicitud_update = true;
    }

    // Botones se mantienen presionados
    else if (
        aumentar.getTiempoPresionadoMs() > TRH_TIEMPO_PRESIONADO &&
        g_pulso_us < VAL_MAX_US
    ) {
        g_pulso_us+=5;
        solicitud_update = true;
    }
    else if (
        reducir.getTiempoPresionadoMs() > TRH_TIEMPO_PRESIONADO &&
        g_pulso_us > VAL_MIN_US
    ) {
        g_pulso_us-=5;
        solicitud_update = true;
    }


    // Servo
    servo.writeMicroseconds(g_pulso_us);

    // Actualizar pantalla
    if ( solicitud_update ){
        Display.update(g_pulso_us);
    }

    tiempo_prev = millis();
}