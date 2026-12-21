#ifndef MENU_H
#define MENU_H
#include "Planet.h"
#include "MenuPointer.h"
#include <grrlib.h>

class Menu {
public:
    GRRLIB_texImg* menuScreen;
    MenuPointer menuPointer[4];
    Planet planetStorage[6];
};

#endif // MENU_H
