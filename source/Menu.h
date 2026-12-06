#ifndef MENU_H
#define MENU_H
#include "Planet.h"
#include <grrlib.h>

class Menu {
public:
    GRRLIB_texImg* menuScreen;
    Planet planetStorage[6];
};

#endif // MENU_H
