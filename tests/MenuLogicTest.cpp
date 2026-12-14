#include <gtest/gtest.h>
#include "../MenuLogic.h"

TEST(MenuLogicTest, KursorNaPoczatkuJestZerem) {
    MenuLogic menu;

    EXPECT_EQ(menu.getKursor(), 0);
}

TEST(MenuLogicTest, ZmianaKursoraZeraNaJeden) {
    MenuLogic menu;

    menu.zmienKursor();

    EXPECT_EQ(menu.getKursor(), 1);
}

TEST(MenuLogicTest, ZmianaKursoraJedenNaZero) {
    MenuLogic menu;

    menu.zmienKursor();
    menu.zmienKursor();

    EXPECT_EQ(menu.getKursor(), 0);
}

TEST(MenuLogicTest, WybranieGry) {
    MenuLogic menu;

    EXPECT_EQ(menu.wybierzOpcje(), OPCJA_GRA);
}

TEST(MenuLogicTest, WybranieGalerii) {
    MenuLogic menu;

    menu.zmienKursor();

    EXPECT_EQ(menu.wybierzOpcje(), OPCJA_GALERIA);
}

TEST(MenuLogicTest, ResetowanieKursora) {
    MenuLogic menu;

    menu.zmienKursor();
    menu.resetujKursor();

    EXPECT_EQ(menu.getKursor(), 0);
}