#ifndef MENU_LOGIC_H
#define MENU_LOGIC_H

enum OpcjaMenu {
    OPCJA_GRA = 0,
    OPCJA_GALERIA = 1
};

class MenuLogic {
private:
    int kursor;

public:
    MenuLogic();

    int getKursor() const;
    void zmienKursor();
    OpcjaMenu wybierzOpcje() const;
    void resetujKursor();
};

#endif
