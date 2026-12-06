#ifndef PLANET_H
#define PLANET_H

#include <grrlib.h>

class Planet {
public:
    int id;
    int positionX;
    int positionY;
    int sizeX;
    int sizeY;
    std::string text;
    GRRLIB_texImg* planetTexture;
    GRRLIB_texImg* planetOverworld;
};

#endif // PLANET_H