#ifndef LEVEL_H
#define LEVEL_H

#include <grrlib.h>
#include <cstdlib>
#include "Fish.h"
#include "Bubble.h"
#include "LiquidAmmoniaBorders.h"
#include "LiquidAmmoniaSpots.h"
#include "Button.h"

class Level {
public:
    GRRLIB_texImg* mapAnimations[10];
    Bubble bubbles[2];
    GRRLIB_texImg* fishMarker;
    GRRLIB_texImg* monsterFishMarker;
    GRRLIB_texImg* underwaterTexture;
    GRRLIB_texImg* levelDecorationTexture;
    LiquidAmmoniaSpot liquidAmmoniaSpots[25];
    LiquidAmmoniaBorder liquidAmmoniaBorder[25];
    Fish fishStorage[20];
    Button pauseButtons[2];
    int maxFish;
    int fishTimer;
    int maxLiquidAmmoniaSpots;
    int maxLiquidAmmoniaBorders;
    int animationTimer;
    int currentAnimation;
    int maxAnimations;
    int levelIndex;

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

    void timer()
    {
        if(fishTimer >= 300)
        {
            for(int i = 0;i<maxFish;i++)
            {
                if(fishStorage[i].active==0)
                {
                    int fishPositionX = 0;
                    int fishPositionY = 0;
                    int fishSizeX = fishStorage[i].sizeX;
                    int fishSizeY = fishStorage[i].sizeY;
                    while(true)
                    {
                        fishPositionX = std::rand() % 641;
                        fishPositionY = std::rand() % 481;
                    
                        if(checkFishLiquidAmmoniaSpotsCollisions(fishPositionX,fishPositionY,fishSizeX,fishSizeY) == 1 &&
                        checkFishLiquidAmmoniaBordersCollisions(fishPositionX,fishPositionY,fishSizeX,fishSizeY) == 0 &&
                        checkFishCollisionsWithOtherFish(fishPositionX,fishPositionY,fishSizeX,fishSizeY) ==0)
                        {
                            break;
                        }
                    }
                    fishStorage[i].positionX = fishPositionX;
                    fishStorage[i].positionY = fishPositionY;
                    fishStorage[i].active =1;
                    break;
                }
            }
            fishTimer =0;
        }
        fishTimer++;
    }

    int checkFishLiquidAmmoniaSpotsCollisions(int fishPositionX, int fishPositionY,int fishSizeX,int fishSizeY)
    {
        for(int i=0;i<maxLiquidAmmoniaSpots;i++)
        {
            if(GRRLIB_RectOnRect(liquidAmmoniaSpots[i].positionX,liquidAmmoniaSpots[i].positionY,liquidAmmoniaSpots[i].sizeX,liquidAmmoniaSpots[i].sizeY,fishPositionX,fishPositionY,fishSizeX,fishSizeY))
            {
                return 1;
            }

        }
        return 0;

    }
    int checkFishLiquidAmmoniaBordersCollisions(int fishPositionX, int fishPositionY,int fishSizeX,int fishSizeY)
    {
        for(int i=0;i<maxLiquidAmmoniaBorders;i++)
        {
            if(GRRLIB_RectOnRect(liquidAmmoniaBorder[i].positionX,liquidAmmoniaBorder[i].positionY,liquidAmmoniaBorder[i].sizeX,liquidAmmoniaBorder[i].sizeY,fishPositionX,fishPositionY,fishSizeX,fishSizeY))
            {
                return 1;
            }

        }
        return 0;
        
    }
    int checkFishCollisionsWithOtherFish(int fishPositionX, int fishPositionY,int fishSizeX,int fishSizeY)
    {
        for(int i=0;i<maxFish;i++)
        {
            if(GRRLIB_RectOnRect(fishStorage[i].positionX,fishStorage[i].positionY,fishStorage[i].sizeX,fishStorage[i].sizeY,fishPositionX,fishPositionY,fishSizeX,fishSizeY))
            {
                return 1;
            }

        }
        return 0;
        
    }
    void moveBubbles()
    {
        for(int i=0;i < 2;i++)
        {
            if(bubbles[i].positionX<640)
            {
                bubbles[i].positionX+=2;
            }
            else
            {
                bubbles[i].positionX = -640;
            }
        }
    }
};

#endif // LEVEL_H
