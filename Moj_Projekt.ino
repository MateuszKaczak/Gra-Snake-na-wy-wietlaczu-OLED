#include <Wire.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <Adafruit_SH110X.h>

#include "Menu.h"
#include "Gra.h"
#include "Galeria.h"

#include "Stale.h"
#include "Tryb.h"


Adafruit_SH1106G display = Adafruit_SH1106G(WIDTH, HEIGHT,OLED_MOSI, OLED_CLK, OLED_DC, OLED_RST, OLED_CS);


Tryb aktualnyTryb = MENU;
Tryb poprzedniTryb = ZERO;


void setup() {
  Serial.begin(9600);
  display.begin(0, true);
  display.display();
  delay(2000);
  display.clearDisplay();
  WypelnijOsiagniecia();
  odblokuj();
  display.setRotation(3);
  pinMode(BUTTON, INPUT);
}

void loop() {
  switch (aktualnyTryb) {
    case MENU:
        menu();
        break;

    case GRA:
        gra();
        break;

    case GALERIA:
        galeria();
        break;
    }
}
