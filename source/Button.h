#ifndef BUTTON_H
#define BUTTON_H

class Button {
public:
    int id;
    int positionX;
    int positionY;
    int sizeX;
    int sizeY;
    std::string text;
    GRRLIB_texImg* buttonTexture;
    GRRLIB_texImg* buttonTextureCheck;
};

#endif // BUTTON_H
