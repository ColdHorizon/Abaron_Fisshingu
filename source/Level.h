#ifndef LEVEL_H
#define LEVEL_H

#include <grrlib.h>
#include "Fish.h"
#include "LiquidAmmoniaBorders.h"
#include "LiquidAmmoniaSpots.h"

class Level {
public:
    GRRLIB_texImg* mapAnimations[10];
    LiquidAmmoniaSpot liquidAmmoniaSpots[50];
    LiquidAmmoniaBorder liquidAmmoniaBorder[35];
    Fish fishStorage[20];
    int maxFish;
    int maxLiquidAmmoniaSpots;
    int maxLiquidAmmoniaBorders;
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
