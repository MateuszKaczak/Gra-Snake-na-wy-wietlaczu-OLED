#ifndef EKRAN_H
#define EKRAN_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <Adafruit_SH110X.h>

#include "Stale.h"
#include "Tekstury.h"
#include "Opisy.h"

class Achievment {
protected:
    Adafruit_SH1106G &display;

public:
    Achievment(Adafruit_SH1106G &ekran)
        : display(ekran) {}

    virtual void wyswietl() = 0;
    //virtual void wyswietl_napis() = 0;
    //virtual void wyswietl_tekst() = 0;

    virtual ~Achievment() = default;
};


class Unlocked : public Achievment{
private:
  const unsigned char* bitmapa_;
  const char* const* napis_;
  uint8_t Napis_Rozmiar_;
public:
  Unlocked(
    Adafruit_SH1106G &ekran,
    const unsigned char* bitmapa,
    const char* const* napisy,
    const uint8_t liczbaNapisow
  )
    : Achievment(ekran),
      bitmapa_(bitmapa),
      napis_(napisy),
      Napis_Rozmiar_(liczbaNapisow) {}

  void wyswietl() override {
    for (uint8_t i = 0; i < Napis_Rozmiar_; i++) {
        display.clearDisplay();
        display.setRotation(3);

        display.drawBitmap(
            0, 0,
            bitmapa_,
            HEIGHT,
            WIDTH,
            SH110X_WHITE
        );

        display.setCursor(0, WIDTH - 30);
        display.setTextSize(1);
        display.setTextColor(SH110X_WHITE);
        display.println(napis_[i]);

        display.display();
        delay(1000);
    }
  }
};

class Locked : public Achievment{
protected:
  const unsigned char* bitmapa_;
  String komunikat_ = "Locked";
public:
  Locked(Adafruit_SH1106G &ekran)
    : Achievment(ekran), bitmapa_(locked_bit) {}

  void wyswietl() override{
    display.clearDisplay();
    display.drawBitmap(
        0, 0,
        bitmapa_,
        HEIGHT,
        WIDTH,
        SH110X_WHITE
    );
    display.setCursor(0, WIDTH - 30);
    display.setTextSize(1);
    display.setTextColor(SH110X_WHITE);
    display.println(komunikat_);

    display.display();
  }
};
#endif