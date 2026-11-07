#ifndef HOOK_H
#define HOOK_H

#include <grrlib.h>

class Hook {
public:
    int positionX;
    int positionY;
    int positionZ = 120;
    int active;
    GRRLIB_texImg* hookTexture;
};

#endif // HOOK_H
