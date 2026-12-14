#include "MenuLogic.h"

MenuLogic::MenuLogic() : kursor(0) {}

int MenuLogic::getKursor() const {
    return kursor;
}

void MenuLogic::zmienKursor() {
    kursor = (kursor == 0) ? 1 : 0;
}

OpcjaMenu MenuLogic::wybierzOpcje() const {
    return (kursor == 0) ? OPCJA_GRA : OPCJA_GALERIA;
}

void MenuLogic::resetujKursor() {
    kursor = 0;
}
