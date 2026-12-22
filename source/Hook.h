#ifndef HOOK_H
#define HOOK_H

#include <grrlib.h>
#include "LiquidAmmoniaSpots.h"
#include "LiquidAmmoniaBorders.h"

class Hook {
public:
    int positionX;
    int positionY;
    int positionZ = 120;
    int sizeX = 20;
    int sizeY = 20;
    int firstMagnetSize = 100;
    int secondMagnetSize = 50;
    int active;
    int placed;
    GRRLIB_texImg* hookTexture;

    void LaunchingHook()
    {
            positionZ--;
            if(positionZ % 5 ==0){
                positionY--;
            }
            if(positionZ % 10==0){
                sizeX--;
                sizeY--;
            }
    }

    void CollidingInAmmonia(LiquidAmmoniaSpot liquidAmmoniaSpots[],LiquidAmmoniaBorder liquidAmmoniaBorders[], int maxLiquidAmmoniaSpots, int maxLiquidAmmoniaBorders)
    {
        for (int i = 0; i < maxLiquidAmmoniaSpots; i++)
        {
            if (GRRLIB_RectOnRect(
            liquidAmmoniaSpots[i].positionX, liquidAmmoniaSpots[i].positionY,
            liquidAmmoniaSpots[i].sizeX, liquidAmmoniaSpots[i].sizeY,
            positionX, positionY, sizeX, sizeY))
            {
                /*for(int j = 0;j< maxLiquidAmmoniaBorders;j++)
                {
                    if(GRRLIB_RectOnRect(liquidAmmoniaBorders[j].positionX, liquidAmmoniaBorders[j].positionY,
                    liquidAmmoniaBorders[j].sizeX, liquidAmmoniaBorders[j].sizeY,
                    positionX, positionY, sizeX, sizeY))
                    {
                        reset();
                        return;
                    }
                }*/
                placed =1;
                return; 
            }
           
            
        }
        reset();
    }
    void reset()
    {
        placed =0;
        active =0;
        positionZ = 120;
        sizeX = 20;
        sizeY = 20;   
    }
};

#endif // HOOK_H
