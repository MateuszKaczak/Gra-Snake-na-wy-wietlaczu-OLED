#include <Wire.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <Adafruit_SH110X.h>
#include <Vector.h>
#include <utility>

#include "Gra.h"
#include "Stale.h"
#include "Tekstury.h"
#include "Tryb.h"

extern Adafruit_SH1106G display;
int score = 0;
enum KIERUNEK{
  up,
  down,
  left,
  right,
};
KIERUNEK kier = right;

std::pair<int, int> snakeStorage[100];
Vector<std::pair<int, int>> snake(snakeStorage);

void kierunek_SNAKE(){
  if(analogRead(JOY_X) > RIGHT){
    kier = right;
  }
  else if(analogRead(JOY_X) < LEFT){
    kier = left;
  }
  if(analogRead(JOY_Y) > DOWN){
    kier = down;
  }
  else if(analogRead(JOY_Y) < UP){
    kier = up;
  }
}

void SNAKE_wspol(){
  kierunek_SNAKE();
  for(int i = snake.size() - 1; i > 0; i--){
    snake[i].first = snake[i-1].first;
    snake[i].second = snake[i-1].second;
}
  switch(kier){
    case left:
      snake[0].second = snake[0].second - 4;
      break;
    case right:
      snake[0].second = snake[0].second + 4;
      break;
    case up:
      snake[0].first = snake[0].first - 4;
      break;
    case down:
      snake[0].first = snake[0].first + 4;
      break;
  }
}

void SNAKE_wyswietl(){
  SNAKE_wspol();
  for(int i = 0; i < snake.size(); i++){
    int x = snake[i].second;
    int y = snake[i].first;
    display.drawRect(x, y, 4, 4, SH110X_WHITE);
  }
}

void wyswietl_ekran(){
  display.drawRect(0, 0, HEIGHT, 100, SH110X_WHITE);
  display.setCursor(0, 110);
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.print("Score: ");
  display.print(score);
  SNAKE_wyswietl();
  display.display();
}

void gra(){
  display.clearDisplay();
  if(poprzedniTryb != aktualnyTryb){
    poprzedniTryb = aktualnyTryb;
    kier = right;
    score = 0;
    snake.clear();
    snake.push_back({2, 14});
    snake.push_back({2, 10});
    snake.push_back({2, 6});
    snake.push_back({2, 2});
  }
  wyswietl_ekran();
  delay(400);
}
