
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <Adafruit_SH110X.h>

#include "Menu.h"
#include "MenuLogic.h"
#include "Stale.h"
#include "Tekstury.h"
#include "Tryb.h"

extern Adafruit_SH1106G display;

MenuLogic logikaMenu;

void menu() {
  if (poprzedniTryb != aktualnyTryb) {
    poprzedniTryb = aktualnyTryb;
    logikaMenu.resetujKursor();
  }

  if (digitalRead(BUTTON) == 1) {
    delay(200);
    display.clearDisplay();
    display.display();

    if (logikaMenu.wybierzOpcje() == OPCJA_GRA) {
      aktualnyTryb = GRA;
    }
    else {
      aktualnyTryb = GALERIA;
    }
  }

  if (analogRead(JOY_Y) < UP || analogRead(JOY_Y) > DOWN) {
    delay(200);
    display.clearDisplay();
    logikaMenu.zmienKursor();
  }

  display.drawBitmap(0, 0, MENU_bit, HEIGHT, WIDTH, SH110X_WHITE);
  display.drawRect(0, logikaMenu.getKursor() * 64, 64, 64, SH110X_WHITE);
  display.display();
}
