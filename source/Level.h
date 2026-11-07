#ifndef LEVEL_H
#define LEVEL_H

#include <grrlib.h>

class Level {
public:
    GRRLIB_texImg* mapAnimations[10];
    int animationTimer;
    int currentAnimation;
    int maxAnimations;

    void animationChange()
    {
        animationTimer++;
        if (animationTimer >= 60)
        {
            if (currentAnimation == maxAnimations)
            {
                currentAnimation = 0;
            }
            else
            {
                currentAnimation++;
            }
            animationTimer = 0;
        }
    }
};

#endif // LEVEL_H
