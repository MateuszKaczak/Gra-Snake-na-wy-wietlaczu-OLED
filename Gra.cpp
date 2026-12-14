#include <Wire.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <Adafruit_SH110X.h>
#include <Vector.h>

#include "Stale.h"
#include "Gra.h"
#include "Tryb.h"
#include "PickUp.h"

extern Adafruit_SH1106G display;
int score = 0;
enum KIERUNEK{
  up,
  down,
  left,
  right,
};
KIERUNEK kier = right;
FRUIT fruit(display);
MEGA_FRUIT mega_fruit(display);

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
  if(fruit.if_picked(snake[0]) == true or mega_fruit.if_picked(snake[0]) == true){
    for(int i=0; i<5; i++){
      display.invertDisplay(i%2);
      delay(100);
    }
    fruit.Score_up(score);
    int n = random(0, 10);
    if(n==7){
      mega_fruit.generuj();
    }
    else{
      fruit.generuj();
    }
    snake.push_back(snake[snake.size()-1]);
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
  SNAKE_wyswietl();
  fruit.wyswietl_FRUIT();
  display.drawRect(0, 0, HEIGHT, 100, SH110X_WHITE);
  display.setCursor(0, 110);
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.print("Score: ");
  display.print(score);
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
    fruit.generuj();
  }
  wyswietl_ekran();
  delay(400);
}