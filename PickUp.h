#include <Wire.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <Adafruit_SH110X.h>
#include <utility>

#include "Tekstury.h"

class FRUIT{
protected:
  Adafruit_SH1106G &display;
private:
  int _pos_x;
  int _pos_y;
  int _punkty = 1;
public:
  FRUIT(Adafruit_SH1106G &ekran)
    : display(ekran) {}

  void wyswietl_FRUIT(){
    display.fillRect(_pos_x+1, _pos_y+1, 4, 4, SH110X_WHITE);
  }
  bool if_picked(std::pair<int, int> para){
    if((para.second >= _pos_x and para.second <= _pos_x+4) and (para.first >= _pos_y and para.first <= _pos_y+4)){
      return true;
    }
    return false;
  }
  void Score_up(int& score){
    score = score + _punkty;
  }
  void generuj(){
    _pos_x = random(2, 15)*4;
    _pos_y = random(2, 24)*4;
  }
};

class MEGA_FRUIT : public FRUIT{
private:
  int _pos_xm;
  int _pos_ym;
  int _punktyM = 10;
public:
  MEGA_FRUIT(Adafruit_SH1106G &ekran) : FRUIT(ekran) {}
  void wyswietl_FRUIT(){
    display.fillRect(_pos_xm+1, _pos_ym+1, 4, 4, SH110X_WHITE);
  }
  bool if_picked(std::pair<int, int> para){
    if((para.second >= _pos_xm and para.second <= _pos_xm+4) and (para.first >= _pos_ym and para.first <= _pos_ym+4)){
      return true;
    }
    return false;
  }
  void Score_up(int& score){
    score = score + _punktyM;
  }
  void generuj(){
    _pos_xm = random(2, 15)*4;
    _pos_ym = random(2, 24)*4;
  }

};
