#ifndef FISH_H
#define FISH_H

#include <grrlib.h>
#include <cstdlib>
#include "Hook.h"

class Fish {
public:
    int positionX;
    int positionY;
    int sizeX = 20;
    int sizeY = 20;
    int movementTimer = 0;
    int active;
    //change when making the attractions system
    int attracted = 1;
    GRRLIB_texImg* fishTexture;

    template <typename Level>
    void Move(Level& level, Hook& hook)
    {   
        if(movementTimer >= 10)
        {
            int movementDirection = checkFishAndHookDistance(hook);

            if (movementDirection == 0 &&
                level.checkFishLiquidAmmoniaBordersCollisions(positionX - 5, positionY - 5, sizeX, sizeY) == 0
            && checkIfFishGoingOutsideTheBox(positionX - 5, positionY - 5)==1)
            {
                positionX -= 5;
                positionY -= 5;
                movementTimer =0;
            }
            else if (movementDirection == 1 &&
                    level.checkFishLiquidAmmoniaBordersCollisions(positionX - 5, positionY, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX - 5, positionY)==1)
            {
                positionX -= 5;
                movementTimer =0;
            }
            else if (movementDirection == 2 &&
                    level.checkFishLiquidAmmoniaBordersCollisions(positionX - 5, positionY + 5, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX - 5, positionY + 5)==1)
            {
                positionX -= 5;
                positionY += 5;
                movementTimer =0;
            }
            else if (movementDirection == 3 &&
                    level.checkFishLiquidAmmoniaBordersCollisions(positionX, positionY + 5, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX, positionY + 5)==1)
            {
                positionY += 5;
                movementTimer =0;
            }
            else if (movementDirection == 4 &&
                    level.checkFishLiquidAmmoniaBordersCollisions(positionX + 5, positionY + 5, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX + 5, positionY + 5)==1)
            {
                positionX += 5;
                positionY += 5;
                movementTimer =0;
            }
            else if (movementDirection == 5 &&
                    level.checkFishLiquidAmmoniaBordersCollisions(positionX + 5, positionY, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX + 5, positionY)==1)
            {
                positionX += 5;
                movementTimer =0;
            }
            else if (movementDirection == 6 &&
                    level.checkFishLiquidAmmoniaBordersCollisions(positionX + 5, positionY - 5, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX + 5, positionY - 5)==1)
            {
                positionX += 5;
                positionY -= 5;
                movementTimer =0;
            }
            else if (movementDirection == 7 &&
                    level.checkFishLiquidAmmoniaBordersCollisions(positionX, positionY - 5, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX, positionY - 5)==1)
            {
                positionY -= 5;
                movementTimer =0;
            }
            else
            {
                movementTimer = 0;
            }
        }
        movementTimer++;
    }

    int checkFishAndHookDistance(Hook& hook)
    {
        if(hook.placed ==1)
        {
            int codeNumber = 0;
            if(GRRLIB_RectOnRect(hook.positionX-hook.secondMagnetSizeX/2,hook.positionY-hook.secondMagnetSizeY/2,hook.secondMagnetSizeX,hook.secondMagnetSizeY,positionX,positionY,sizeX,sizeY))
            {
                if(attracted == 1)
                {
                    if(positionX > hook.positionX) 
                    {
                        codeNumber +=1;
                    }
                    else if(positionX < hook.positionX) 
                    {
                        codeNumber +=2;
                    }
                    else 
                    {
                        codeNumber +=3;
                    }
                    if(positionY > hook.positionY) 
                    {
                        codeNumber +=10;
                    }
                    else if(positionY < hook.positionY) 
                    {
                        codeNumber +=20;
                    }
                    else 
                    {
                        codeNumber +=30;
                    }
                }
            }
            else if(GRRLIB_RectOnRect(hook.positionX-hook.firstMagnetSizeX/2,hook.positionY-hook.firstMagnetSizeY/2,hook.firstMagnetSizeX,hook.firstMagnetSizeY,positionX,positionY,sizeX,sizeY))
            {
                if(attracted == 1)
                {
                    if(positionX > hook.positionX) 
                    {
                        codeNumber +=1;
                    }
                    else if(positionX < hook.positionX) 
                    {
                        codeNumber +=2;
                    }
                    else 
                    {
                        codeNumber +=3;
                    }
                    if(positionY > hook.positionY) 
                    {
                        codeNumber +=10;
                    }
                    else if(positionY < hook.positionY) 
                    {
                        codeNumber +=20;
                    }
                    else 
                    {
                        codeNumber +=30;
                    }
                }
            }
            else
            {
                return std::rand() % 9;
            }

            switch(codeNumber)
            {
                case 11:
                    return 0;
                break;
                case 12:
                    return 6;
                break;
                case 13:
                    return 7;
                break;
                case 21:
                    return 2;
                break;
                case 22:
                    return 4;
                break;
                case 23:
                    return 3;
                break;
                case 31:
                    return 1;
                break;
                case 32:
                    return 5;
                break;
                case 33:
                    return 8;
                break;
                default:
                    return std::rand() % 9;
                break;
                
                
            }
            
        }
        return std::rand() % 9;
    }

    int checkIfFishGoingOutsideTheBox(int positionX,int positionY)
    {
        if(positionX > 0 && positionX < 640 && positionY > 0 && positionY < 480)
        {
            return 1;
        }
        return 0;
    }
};

#endif // FISH_H
