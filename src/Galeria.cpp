#include "Galeria.h"
#include "Achievment.h"
#include "Tryb.h"

extern Adafruit_SH1106G display;

Unlocked hyp(display, hypergamy, hypergamy_opis, hypergamy_opis_rozmiar);
Unlocked chud(display, chudjack, chudjack_opis, chudjack_opis_rozmiar);
Unlocked TETO(display, PEAK, chat_is_this_peak, chat_is_this_peak_rozmiar);
Unlocked PETER(display, PG, piotr_gryf, piotr_gryf_rozmiar);
Locked locked(display);

int aktualneOsiagniecie = 0;
int poprzednieOsiagniecie = -1;

enum Tryb_osi{
  LISTA,
  WYBR
};
Tryb_osi akt_tryb = LISTA;

Achievment* Osiagniecia[8][2];

bool czy_odblokowane[8];

void odblokuj(){
  czy_odblokowane[0] = 1;
  czy_odblokowane[1] = 1;
  czy_odblokowane[2] = 1;
  czy_odblokowane[3] = 1;
}

void WypelnijOsiagniecia(){
  Osiagniecia[0][1] = &hyp;
  Osiagniecia[1][1] = &chud;
  Osiagniecia[2][1] = &TETO;
  Osiagniecia[3][1] = &PETER;

  for(int i = 0; i<8; i++){
    Osiagniecia[i][0] = &locked;
  }
}
void zmienOsiagniecie(int kierunek){
  aktualneOsiagniecie += kierunek;
}
void f_WYBR(){
  Osiagniecia[aktualneOsiagniecie][czy_odblokowane[aktualneOsiagniecie]] -> wyswietl();
  delay(1000);
  poprzednieOsiagniecie = -1;
  akt_tryb = LISTA;
}
void f_LISTA(){
  int x = analogRead(JOY_X);
    if (x >= RIGHT){
      zmienOsiagniecie(1);
      delay(200);
    }
    else if(x <= LEFT && aktualneOsiagniecie > 0){
      zmienOsiagniecie(-1);
      delay(200);
    }
    if(aktualneOsiagniecie != poprzednieOsiagniecie){
      poprzednieOsiagniecie = aktualneOsiagniecie;
      display.clearDisplay();
      for(int i=0; i*32<=WIDTH; i++){
        for(int j=0; j*32<=HEIGHT; j++){
          if(czy_odblokowane[2*i+j] == 0){
            display.drawBitmap(j*32, i*32, Osiagniecie_Ikona_Zablokowany, 32, 32, SH110X_WHITE);
          }
          else{
            display.drawBitmap(j*32, i*32, Osiagniecie_Ikona_Odblokowany, 32, 32, SH110X_WHITE);
          }
        }
      }
      if(aktualneOsiagniecie == 8) aktualneOsiagniecie = 0;
      int poz_ox = aktualneOsiagniecie % 2;
      int poz_oy = aktualneOsiagniecie / 2;
      display.drawRect(32*poz_ox, 32*poz_oy, 32, 32 , SH110X_WHITE);
      display.display();
    }
  if(digitalRead(BUTTON) != 0){
    akt_tryb = WYBR;
  }
}


void galeria(){
  if(poprzedniTryb != aktualnyTryb){
    poprzedniTryb = aktualnyTryb;
    aktualneOsiagniecie = 0;
    poprzednieOsiagniecie = -1;
  }
  switch (akt_tryb){
    case WYBR:
      f_WYBR();
      break;
    case LISTA:
      f_LISTA();
      break;
  }
}
