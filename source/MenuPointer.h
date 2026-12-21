#ifndef MENU_POINTER_H
#define MENU_POINTER_H

#include <grrlib.h>

class MenuPointer {
public:
    int positionX;
    int positionY;
    int modifierX;
    int modifierY;
    int rotation = 0;
    void changeRotation()
    {
        if(rotation == 360)
        {
            rotation = 0;
        }
        else
        {
            rotation++;
        }
    }
};

#endif // MENU_POINTER_H
