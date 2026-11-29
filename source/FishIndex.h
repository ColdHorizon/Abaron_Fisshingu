#ifndef FISH_INDEX_H
#define FISH_INDEX_H

#include "Fish.h"
#include "Filtrazalo_png.h"
#include "MiningGoliathYellowEyes_png.h"
#include "Terefactua_png.h"
#include "Drazus_png.h"
#include "Radus_png.h"
#include "Tiricatlis_png.h"
class FishIndex {
public:
    GRRLIB_texImg* filtrazaloTexture;
    GRRLIB_texImg* miningGoliathYellowEyesTexture;
    GRRLIB_texImg* terefactuaTexture;
    GRRLIB_texImg* drazusTexture;
    GRRLIB_texImg* radusTexture;
    GRRLIB_texImg* tiricatlisTexture;
    void addFishStats(Fish& fish,int levelIndex)
    {
        int randomFish = std::rand() % 501;
        if(levelIndex==2)
        {
            if(randomFish == 500)
            {
                fish.fishName = "MiningGoliathYellowEyes";
                fish.fishTexture = miningGoliathYellowEyesTexture;
            }
            else if(randomFish > 480)
            {
                fish.fishName = "Terefactua";
                fish.fishTexture = terefactuaTexture;
            }
            else if(randomFish > 350)
            {
                fish.fishName = "Drazus";
                fish.fishTexture = drazusTexture;
            }
            else if(randomFish > 220)
            {
                fish.fishName = "Radus";
                fish.fishTexture = radusTexture;
            }
            else if(randomFish >= 100)
            {
                fish.fishName = "Filtrazalo";
                fish.fishTexture = filtrazaloTexture;
            }
            else
            {
                fish.fishName = "Tiricatlis";
                fish.fishTexture = tiricatlisTexture;
            }

            fish.underwaterSizeX = fish.fishTexture->w;
            fish.underwaterSizeY = fish.fishTexture->h;
            fish.flipSizeX = fish.fishTexture->w;
        }
    }
    void loadImages()
    {
        filtrazaloTexture = GRRLIB_LoadTexture(Filtrazalo_png);
        GRRLIB_SetHandle(filtrazaloTexture,filtrazaloTexture->w / 2,filtrazaloTexture->h / 2);

        miningGoliathYellowEyesTexture = GRRLIB_LoadTexture(MiningGoliathYellowEyes_png);
        GRRLIB_SetHandle(miningGoliathYellowEyesTexture, miningGoliathYellowEyesTexture->w / 2, miningGoliathYellowEyesTexture->h / 2);

        terefactuaTexture = GRRLIB_LoadTexture(Terefactua_png);
        GRRLIB_SetHandle(terefactuaTexture, terefactuaTexture->w / 2, terefactuaTexture->h / 2);

        drazusTexture = GRRLIB_LoadTexture(Drazus_png);
        GRRLIB_SetHandle(drazusTexture, drazusTexture->w / 2, drazusTexture->h / 2);

        radusTexture = GRRLIB_LoadTexture(Radus_png);
        GRRLIB_SetHandle(radusTexture, radusTexture->w / 2, radusTexture->h / 2);

        tiricatlisTexture = GRRLIB_LoadTexture(Tiricatlis_png);
        GRRLIB_SetHandle(tiricatlisTexture, tiricatlisTexture->w / 2, tiricatlisTexture->h / 2);
    }
};

#endif // FISH_INDEX_H
