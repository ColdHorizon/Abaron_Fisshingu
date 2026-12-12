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
        int randomFish = std::rand() % 100;
        //int randomFish =99;
        if(levelIndex==2)
        {
            if(randomFish == 99)
            {
                fish.monster = 1;
                fish.fishName = "Mining Goliath Yellow Eyes";
                fish.fishTexture = miningGoliathYellowEyesTexture;
                fish.underwaterSizeMulti =3;
                fish.attractionChance = 100;
                fish.activeTime = 27260;
                fish.reflexChance = std::rand() % 500 + 60;
                fish.fishPowerActionTimer = 20;
                fish.fishPowerActionPassive1 = -11.05;
                fish.fishPowerActionPassive2 = -11.00;
                fish.fishPowerActionPassive3 = -8.50;
                fish.fishPowerActionPassive4 = -8.10;
                fish.fishPowerActionPassive5 = 10.50;
                fish.fishPowerActionPassive6 = 10.20;
                fish.fishPowerActionNeutral1 = -10.75;
                fish.fishPowerActionNeutral2 = -10.40;
                fish.fishPowerActionNeutral3 = 15.00;
                fish.fishPowerActionNeutral4 = -7.00;
                fish.fishPowerActionNeutral5 = 10.00;
                fish.fishPowerActionNeutral6 = -10.20;
                fish.fishPowerActionAgressive1 = 16.00;
                fish.fishPowerActionAgressive2 = -15.30;
                fish.fishPowerActionAgressive3 = 10.90;
                fish.fishPowerActionAgressive4 = -17.00;
                fish.fishPowerActionAgressive5 = 14.50;
                fish.fishPowerActionAgressive6 = 12.00;
            }
            else if(randomFish >= 80)
            {
                fish.monster = 0;
                fish.fishName = "Terefactua";
                fish.fishTexture = terefactuaTexture;
                fish.underwaterSizeMulti =1;
                fish.attractionChance = 50;
                fish.activeTime = 7260;
                fish.reflexChance = std::rand() % 800 + 60;
                fish.fishPowerActionTimer = 40;
                fish.fishPowerActionPassive1 = -7.05;
                fish.fishPowerActionPassive2 = -7.00;
                fish.fishPowerActionPassive3 = -1.50;
                fish.fishPowerActionPassive4 = -1.10;
                fish.fishPowerActionPassive5 = 5.50;
                fish.fishPowerActionPassive6 = 5.20;
                fish.fishPowerActionNeutral1 = -6.75;
                fish.fishPowerActionNeutral2 = -5.40;
                fish.fishPowerActionNeutral3 = 7.00;
                fish.fishPowerActionNeutral4 = -5.00;
                fish.fishPowerActionNeutral5 = 2.00;
                fish.fishPowerActionNeutral6 = -4.20;
                fish.fishPowerActionAgressive1 = 6.00;
                fish.fishPowerActionAgressive2 = -5.30;
                fish.fishPowerActionAgressive3 = 2.90;
                fish.fishPowerActionAgressive4 = -7.00;
                fish.fishPowerActionAgressive5 = 6.50;
                fish.fishPowerActionAgressive6 = 2.00;
            }
            else if(randomFish >= 50)
            {
                fish.monster = 0;
                fish.fishName = "Drazus";
                fish.fishTexture = drazusTexture;
                fish.underwaterSizeMulti =1;
                fish.attractionChance = 30;
                fish.activeTime = 7260;
                fish.reflexChance = std::rand() % 1000 + 60;
                fish.fishPowerActionTimer = 50;
                fish.fishPowerActionPassive1 = -5.05;
                fish.fishPowerActionPassive2 = -4.00;
                fish.fishPowerActionPassive3 = -2.50;
                fish.fishPowerActionPassive4 = -2.10;
                fish.fishPowerActionPassive5 = 3.50;
                fish.fishPowerActionPassive6 = 2.20;
                fish.fishPowerActionNeutral1 = -4.75;
                fish.fishPowerActionNeutral2 = -3.40;
                fish.fishPowerActionNeutral3 = 5.00;
                fish.fishPowerActionNeutral4 = -3.00;
                fish.fishPowerActionNeutral5 = 0.00;
                fish.fishPowerActionNeutral6 = -2.20;
                fish.fishPowerActionAgressive1 = 2.00;
                fish.fishPowerActionAgressive2 = -5.30;
                fish.fishPowerActionAgressive3 = 2.90;
                fish.fishPowerActionAgressive4 = -4.00;
                fish.fishPowerActionAgressive5 = 5.10;
                fish.fishPowerActionAgressive6 = 3.00;
            }
            else if(randomFish >= 35)
            {
                fish.monster = 0;
                fish.fishName = "Radus";
                fish.fishTexture = radusTexture;
                fish.underwaterSizeMulti =1;
                fish.attractionChance = 25;
                fish.activeTime = 7260;
                fish.reflexChance = std::rand() % 1500 + 60;
                fish.fishPowerActionTimer = 60;
                fish.fishPowerActionPassive1 = -4.05;
                fish.fishPowerActionPassive2 = -4.00;
                fish.fishPowerActionPassive3 = -2.50;
                fish.fishPowerActionPassive4 = -1.10;
                fish.fishPowerActionPassive5 = 2.50;
                fish.fishPowerActionPassive6 = 1.20;
                fish.fishPowerActionNeutral1 = -4.75;
                fish.fishPowerActionNeutral2 = -3.40;
                fish.fishPowerActionNeutral3 = 4.00;
                fish.fishPowerActionNeutral4 = -2.00;
                fish.fishPowerActionNeutral5 = 1.00;
                fish.fishPowerActionNeutral6 = -2.20;
                fish.fishPowerActionAgressive1 = 0.00;
                fish.fishPowerActionAgressive2 = -4.30;
                fish.fishPowerActionAgressive3 = 2.90;
                fish.fishPowerActionAgressive4 = -3.00;
                fish.fishPowerActionAgressive5 = 4.10;
                fish.fishPowerActionAgressive6 = 3.00;
            }
            else if(randomFish >= 20)
            {
                fish.monster = 0;
                fish.fishName = "Filtrazalo";
                fish.fishTexture = filtrazaloTexture;
                fish.underwaterSizeMulti =1;
                fish.attractionChance = 20;
                fish.activeTime = 7260;
                fish.reflexChance = std::rand() % 1800 + 60;
                fish.fishPowerActionTimer = 60;
                fish.fishPowerActionPassive1 = -4.05;
                fish.fishPowerActionPassive2 = -4.00;
                fish.fishPowerActionPassive3 = -2.90;
                fish.fishPowerActionPassive4 = -1.10;
                fish.fishPowerActionPassive5 = 2.00;
                fish.fishPowerActionPassive6 = 1.00;
                fish.fishPowerActionNeutral1 = -3.75;
                fish.fishPowerActionNeutral2 = -2.40;
                fish.fishPowerActionNeutral3 = 2.00;
                fish.fishPowerActionNeutral4 = -2.00;
                fish.fishPowerActionNeutral5 = 1.00;
                fish.fishPowerActionNeutral6 = -2.20;
                fish.fishPowerActionAgressive1 = 0.00;
                fish.fishPowerActionAgressive2 = -4.30;
                fish.fishPowerActionAgressive3 = 1.90;
                fish.fishPowerActionAgressive4 = -2.00;
                fish.fishPowerActionAgressive5 = 4.10;
                fish.fishPowerActionAgressive6 = 3.00;
            }
            else
            {
                fish.monster = 0;
                fish.fishName = "Tiricatlis";
                fish.fishTexture = tiricatlisTexture;
                fish.underwaterSizeMulti =1;
                fish.attractionChance = 10;
                fish.activeTime = 7260;
                fish.reflexChance = std::rand() % 2000 + 60;
                fish.fishPowerActionTimer = 60;
                fish.fishPowerActionPassive1 = -4.05;
                fish.fishPowerActionPassive2 = -4.00;
                fish.fishPowerActionPassive3 = -2.90;
                fish.fishPowerActionPassive4 = -1.10;
                fish.fishPowerActionPassive5 = 1.20;
                fish.fishPowerActionPassive6 = 1.00;
                fish.fishPowerActionNeutral1 = -3.75;
                fish.fishPowerActionNeutral2 = -2.40;
                fish.fishPowerActionNeutral3 = 1.20;
                fish.fishPowerActionNeutral4 = -2.00;
                fish.fishPowerActionNeutral5 = 1.00;
                fish.fishPowerActionNeutral6 = -2.50;
                fish.fishPowerActionAgressive1 = 0.00;
                fish.fishPowerActionAgressive2 = -4.30;
                fish.fishPowerActionAgressive3 = 1.40;
                fish.fishPowerActionAgressive4 = -2.00;
                fish.fishPowerActionAgressive5 = 3.10;
                fish.fishPowerActionAgressive6 = 2.50;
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
    void unloadImages()
    {
        GRRLIB_FreeTexture(filtrazaloTexture);
        GRRLIB_FreeTexture(miningGoliathYellowEyesTexture);
        GRRLIB_FreeTexture(terefactuaTexture);
        GRRLIB_FreeTexture(drazusTexture);
        GRRLIB_FreeTexture(radusTexture);
        GRRLIB_FreeTexture(tiricatlisTexture);
    }
};

#endif // FISH_INDEX_H
