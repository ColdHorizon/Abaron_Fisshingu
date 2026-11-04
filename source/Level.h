#ifndef LEVEL_H
#define LEVEL_H

#include <grrlib.h>

class Level {
public:
    GRRLIB_texImg* mapAnimations[10];
    int animationTimer;
    int currentAnimation;
    int maxAnimations;
};

#endif // LEVEL_H
