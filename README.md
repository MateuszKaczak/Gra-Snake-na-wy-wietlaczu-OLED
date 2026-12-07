# THE WĄŻ 5
Projekt na zaliczenie. Gra Snake na mikrokontrolerze ESP32-S3 na wyświetlaczu OLED. Grę można uruchomić w środowisku Arduino IDE, po uprzednim podłączeniu mikrokontrolera i komponentów wypisanych poniżej:
# Użyte komponenty:
- ESP32-S3
- Wyświetlacz OLED SH1006
- Płytka stykowa
- Przewody
- Przycisk
- Joystick
# Funkcjonalność
Gra będzie działała w trzech trybach:
- GRA, właściwa gra w snake,
- GALERIA, galeria z osiągnięciami odblokowanymi podczas gry,
- MENU, tryb pozwalający na wybór pozostałych trybów.
# Schemat plików
![Struktura plików](doc/SNAKE_diagram.png)
# Przygotowanie tekstur
W celu wyświetlenia obrazków (ikon oraz osiągnięć), pliki z rozszerzeniem png przekonwertowano na bitmapy z użyciem strony https://javl.github.io/image2cpp/?utm_source=chatgpt.com. Pliki png z teksturami znajdują się w folderze assets.
# Środowisko programistyczne:
- Arduino IDE
# Język programowania:
- C++
# Wykorzystane biblioteki:
- Wire
- Adafruit_GFX
- SPI
- Adafruit_SH110X
