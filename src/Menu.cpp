#include <Wire.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <Adafruit_SH110X.h>

#include "Menu.h"
#include "Stale.h"
#include "Tekstury.h"
#include "Tryb.h"

extern Adafruit_SH1106G display;
int kursor = 0;


void menu(){
  if(poprzedniTryb != aktualnyTryb){
    poprzedniTryb = aktualnyTryb;
    kursor = 0;
  }
  if(digitalRead(BUTTON) == 1){
    delay(200);
    display.clearDisplay();
    display.display();
    if(kursor == 0){
      aktualnyTryb = GRA;
    }
    else{
      aktualnyTryb = GALERIA;
    }
  }
  if(analogRead(JOY_Y) < UP or analogRead(JOY_Y) > DOWN){
    delay(200);
    display.clearDisplay();
    if(kursor == 0){
      kursor = 1;
    }
    else{
      kursor = 0;
    }
  }
  display.drawBitmap(0, 0, MENU_bit, HEIGHT, WIDTH, SH110X_WHITE);
  display.drawRect(0, kursor*64, 64, 64, SH110X_WHITE);
  display.display();
}

