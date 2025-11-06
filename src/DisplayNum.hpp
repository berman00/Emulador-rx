#pragma once

#include "TFT_eSPI.h"
    
enum unidad_t {
    CELSIUS,
    FAHRENHEIT
};

enum modo_t {
    Disp_MEDICION,
    Disp_CALIBRACION
};

enum submodo_t {
    Disp_CALIB_POTE,
    Disp_CALIB_GANANCIA
};

class DisplayNum {
public:

    DisplayNum() : tft(TFT_eSPI()) {}

    void init();

    void update(int16_t num);
    
private:

    TFT_eSPI tft;

    int16_t prev_num;

};

extern DisplayNum Display;