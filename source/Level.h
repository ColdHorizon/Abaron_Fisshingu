#ifndef LEVEL_H
#define LEVEL_H

#include <grrlib.h>
#include <cstdlib>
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
    int fishTimer;
    int maxLiquidAmmoniaSpots;
    int maxLiquidAmmoniaBorders;
    int animationTimer;
    int currentAnimation;
    int maxAnimations;

    void timer()
    {
        if(fishTimer >= 600)
        {
            for(int i = 0;i<maxFish;i++)
            {
                if(fishStorage[i].active==0)
                {
                    fishStorage[i].positionX = std::rand() % 481;
                    fishStorage[i].positionY = std::rand() % 641;
                    fishStorage[i].active =1;
                    break;
                }
            }
            fishTimer =0;
        }
        fishTimer++;
    }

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
