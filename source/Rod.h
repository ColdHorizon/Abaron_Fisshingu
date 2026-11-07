#ifndef ROD_H
#define ROD_H

#include <grrlib.h>

class Rod {
public:
    int positionX;
    int positionY;
    GRRLIB_texImg* rodTexture;

    void ChangePosition(int change)
    {
        if (change == 1 && positionX < 560)
        {
            positionX+=2;
        }
        else if (change == 2 && positionX > 0)
        {
            positionX-=2;
        }
        else if (change == 3 && positionY < 420)
        {
            positionY+=2;
        }
        else if (change == 4 && positionY > 325)
        {
            positionY-=2;
        }
    }

};

#endif // ROD_H
