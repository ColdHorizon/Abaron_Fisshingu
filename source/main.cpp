#include <grrlib.h>
#include <gccore.h>
#include <grrmod.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include "Level.h"
#include "Rod.h"
#include "Hook.h"
#include "LiquidAmmoniaSpots.h"
#include "HydroArcha_png.h"
#include "HydroArcha2_png.h"
#include "AvaliRod_png.h"
#include "Bobber_png.h"

Level HydroArcha;
Rod avaliRod;
Hook hookStorage[1];
int debug = 1;

void Load()
{
    HydroArcha.animationTimer = 0;
    HydroArcha.currentAnimation = 0;
    HydroArcha.maxAnimations = 1;
    HydroArcha.maxLiquidAmmoniaSpots = 50;
    avaliRod.positionX = 420;
    avaliRod.positionY = 350;
    hookStorage[0].active = 0;
    avaliRod.rodTexture = GRRLIB_LoadTexture(AvaliRod_png);
    hookStorage[0].hookTexture = GRRLIB_LoadTexture(Bobber_png);
    HydroArcha.mapAnimations[0] = GRRLIB_LoadTexture(HydroArcha_png);
    HydroArcha.mapAnimations[1] = GRRLIB_LoadTexture(HydroArcha2_png);

    LiquidAmmoniaSpot liquidAmmoniaSpotsRec[50] = {
        { 0, 318, 12, 43 }, { 12, 318, 13, 43 }, { 25, 318, 13, 43 }, { 38, 318, 13, 49 }, { 51, 318, 13, 49 },
        { 64, 318, 12, 62 }, { 76, 318, 13, 62 }, { 89, 318, 13, 62 }, { 102, 318, 13, 73 }, { 115, 318, 13, 87 },
        { 128, 318, 12, 87 }, { 140, 318, 13, 98 }, { 153, 322, 13, 94 }, { 166, 322, 13, 94 }, { 179, 322, 13, 94 },
        { 192, 322, 12, 101 }, { 204, 322, 13, 101 }, { 217, 322, 13, 101 }, { 230, 322, 13, 101 }, { 243, 322, 13, 108 },
        { 256, 322, 12, 108 }, { 268, 326, 13, 104 }, { 281, 326, 13, 104 }, { 294, 326, 13, 104 }, { 307, 326, 13, 104 },
        { 320, 326, 12, 104 }, { 332, 326, 13, 104 }, { 345, 326, 13, 112 }, { 358, 326, 13, 112 }, { 371, 326, 13, 112 },
        { 384, 337, 12, 101 }, { 396, 337, 13, 101 }, { 409, 337, 13, 101 }, { 422, 337, 13, 101 }, { 435, 337, 13, 101 },
        { 448, 337, 12, 101 }, { 460, 337, 13, 110 }, { 473, 349, 13, 98 }, { 486, 349, 13, 98 }, { 499, 349, 13, 106 },
        { 512, 349, 12, 106 }, { 524, 349, 13, 114 }, { 537, 363, 13, 100 }, { 550, 371, 13, 92 }, { 563, 371, 13, 92 },
        { 576, 371, 12, 92 }, { 588, 371, 13, 92 }, { 601, 371, 13, 92 }, { 614, 381, 13, 82 }, { 627, 381, 13, 82 }
    };

    for (int i = 0; i < HydroArcha.maxLiquidAmmoniaSpots; i++)
    {
        HydroArcha.liquidAmmoniaSpots[i] = liquidAmmoniaSpotsRec[i];
    }
}

int main(int argc, char **argv)
{
    

    GRRLIB_Init();
    Load();

    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);
    WPAD_SetVRes(WPAD_CHAN_0, 640, 480);
    while(true)
    {
        HydroArcha.animationChange();

        WPAD_ScanPads();
        GRRLIB_DrawImg(0, 0, HydroArcha.mapAnimations[HydroArcha.currentAnimation], 0, 1, 1, 0xFFFFFFFF);
        if (debug == 1)
        {
            for (int i = 0; i < HydroArcha.maxLiquidAmmoniaSpots; i++)
            {
                GRRLIB_Rectangle(HydroArcha.liquidAmmoniaSpots[i].positionX, HydroArcha.liquidAmmoniaSpots[i].positionY, HydroArcha.liquidAmmoniaSpots[i].sizeX, HydroArcha.liquidAmmoniaSpots[i].sizeY, 0x0000FFFF, true);
            }
        }
        if (hookStorage[0].active == 1)
        {
            if (hookStorage[0].positionZ >= 0)
            {
                hookStorage[0].LaunchingHook();
            }
            else
            {
                hookStorage[0].IsCollidingWithLiquidAmmoniaSpots(HydroArcha.liquidAmmoniaSpots, HydroArcha.maxLiquidAmmoniaSpots);
            }
            GRRLIB_DrawImg(hookStorage[0].positionX, hookStorage[0].positionY, hookStorage[0].hookTexture, 0,hookStorage[0].sizeX/20.0f,hookStorage[0].sizeY/20.0f, 0xFFFFFFFF);
        }
        GRRLIB_DrawImg(avaliRod.positionX, avaliRod.positionY, avaliRod.rodTexture, 0, 1.5, 1.5, 0xFFFFFFFF);
        GRRLIB_Render();

        if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_HOME)
        {
            break;
        }
        if (WPAD_ButtonsHeld(WPAD_CHAN_0) & WPAD_BUTTON_UP)
        {
            avaliRod.ChangePosition(1);
        }
        else if (WPAD_ButtonsHeld(WPAD_CHAN_0) & WPAD_BUTTON_DOWN)
        {
            avaliRod.ChangePosition(2);
        }
        if (WPAD_ButtonsHeld(WPAD_CHAN_0) & WPAD_BUTTON_LEFT)
        {
            avaliRod.ChangePosition(4);
        }
        else if (WPAD_ButtonsHeld(WPAD_CHAN_0) & WPAD_BUTTON_RIGHT)
        {
            avaliRod.ChangePosition(3);
        }
        if ((WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_A) && hookStorage[0].active == 0)
        {
            hookStorage[0].positionX = avaliRod.positionX+65;
            hookStorage[0].positionY = avaliRod.positionY;
            hookStorage[0].active = 1;
        }
    }


    return 0;
}
