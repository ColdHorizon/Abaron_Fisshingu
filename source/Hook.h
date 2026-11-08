#ifndef HOOK_H
#define HOOK_H

#include <grrlib.h>
#include "WaterSpots.h"

class Hook {
public:
    int positionX;
    int positionY;
    int positionZ = 120;
    int sizeX = 20;
    int sizeY = 20;
    int active;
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

    void IsCollidingWithAWaterSpot(WaterSpots waterSpots[], int maxWaterSpots)
    {
        for (int i = 0; i < maxWaterSpots; i++)
        {
            if (GRRLIB_RectOnRect(
                    waterSpots[i].positionX, waterSpots[i].positionY,
                    waterSpots[i].sizeX, waterSpots[i].sizeY,
                    positionX, positionY, sizeX, sizeY))
                    {
                       return; 
                    }
           
            
        }
        active =0;
        positionZ = 120;
        sizeX = 20;
        sizeY = 20;    
    }
};

#endif // HOOK_H
