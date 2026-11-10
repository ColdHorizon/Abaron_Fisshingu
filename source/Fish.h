#ifndef FISH_H
#define FISH_H

#include <grrlib.h>

class Fish {
public:
    int positionX;
    int positionY;
    int sizeX = 20;
    int sizeY = 20;
    int active;
    GRRLIB_texImg* fishTexture;
};

#endif // FISH_H
