#include "DisplayNum.hpp"

#include "Arduino.h"
#include "Wire.h"
#include <stdint.h>
#include <math.h>

#define FUENTE_NUM 7


inline void num2string(int16_t num, char* out_str_buffer) {
    sprintf(out_str_buffer, "%4d", num);
}

void DisplayNum::init(){

    tft.init();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.setTextFont(FUENTE_NUM);
    
}

void DisplayNum::update(int16_t num){

    
    // Buffer para el numero
    char num_str[10];

    // Centro de la pantalla
    int posx = tft.width()/2;
    int posy = tft.height()/2;


    // Borro el digito anterior
    tft.setTextColor(TFT_BLACK);
    num2string(this->prev_num, num_str);
    tft.drawString(num_str, posx, posy);

    // Escribo el nuevo digito
    tft.setTextColor(TFT_GREEN);
    num2string(num, num_str);
    tft.drawString(num_str, posx, posy);
    
    // Asigno los nuevos valores
    this->prev_num = num;

}


DisplayNum Display = DisplayNum();