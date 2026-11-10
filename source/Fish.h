#ifndef FISH_H
#define FISH_H

#include <grrlib.h>

class Fish {
public:
    int positionX;
    int positionY;
    int sizeX;
    int sizeY;
    int active;
    GRRLIB_texImg* fishTexture;
};

#endif // FISH_H
