#ifndef FISH_H
#define FISH_H

#include <grrlib.h>
#include <cstdlib>

class Fish {
public:
    int positionX;
    int positionY;
    int sizeX = 20;
    int sizeY = 20;
    int active;
    GRRLIB_texImg* fishTexture;

    void Move()
    {
        int movementDirection = std::rand() % 8;
        if(movementDirection == 0)
        {

        }
        else if(movementDirection == 1)
        {

        }
        else if(movementDirection == 2)
        {
            
        }
        else if(movementDirection == 3)
        {
            
        }
        else if(movementDirection == 4)
        {
            
        }
        else if(movementDirection == 5)
        {
            
        }
        else if(movementDirection == 6)
        {
            
        }
        else
        {
            
        }
    }
};

#endif // FISH_H
