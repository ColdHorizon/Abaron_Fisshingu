#ifndef ROD_H
#define ROD_H

#include <grrlib.h>

class Rod {
public:
    int positionX = 320;
    int positionY = 375;
    int reeling;
    GRRLIB_texImg* rodTexture;

    void ChangePosition(int change)
    {
        if (change == 1 && positionY > 350)
        {
            positionY-=2;
        }
        else if (change == 2 && positionY < 400)
        {
            positionY+=2;
        }
        else if (change == 3 && positionX < 560)
        {
            positionX+=2;
        }
        else if (change == 4 && positionX > -50)
        {
            positionX-=2;
        }
    }

};

#endif // ROD_H
