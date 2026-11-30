#include <Arduino.h>
#include <SPI.h>
#include <FastLED.h>
#include <avr/pgmspace.h>
//pokemon
//#include "charmander.h"
//#include "eevee.h"
//#include "magikarp.h"
//#include "pikachu.h"
//#include "vaporeon.h"

//early 2000s animated shows (mostly)
#include "perry.h"
//#include "fry.h"
//#include "marge.h"
//#include "blossom.h"
//#include "toph.h"

#define X PERRY_WIDTH
#define Y PERRY_HEIGHT
#define IMG perry

#define DATA_PIN 11
#define CLOCK_PIN 13

#define LOOPS 10
#define DELAY 0
#define PRE 25

CRGB leds[X];

void setup() {
    FastLED.addLeds<APA102, DATA_PIN, CLOCK_PIN, BGR>(leds, X);
    //FastLED.setBrightness(100);
    FastLED.clear(true);
}

void loop(){
    //FastLED.clear(true);
    //FastLED.delay(PRE);
    for(int i = 0; i < Y; i++){ //column
        memcpy_P((void*)leds, (const void*)&IMG[i * X], X * sizeof(CRGB)); 
        FastLED.show();
        //FastLED.delay(DELAY);
    }
}