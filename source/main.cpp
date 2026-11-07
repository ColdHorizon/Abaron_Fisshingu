#include <grrlib.h>
#include <gccore.h>
#include <grrmod.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include "Level.h"
#include "Rod.h"
#include "Hook.h"
#include "HydroArcha_png.h"
#include "HydroArcha2_png.h"
#include "AvaliRod_png.h"

Level HydroArcha;
Rod avaliRod;
Hook hookStorage[1];

void Load()
{
    HydroArcha.animationTimer = 0;
    HydroArcha.currentAnimation = 0;
    HydroArcha.maxAnimations = 1;
    avaliRod.positionX = 420;
    avaliRod.positionY = 350;
    hookStorage[0].active = 0;
    avaliRod.rodTexture = GRRLIB_LoadTexture(AvaliRod_png);
    HydroArcha.mapAnimations[0] = GRRLIB_LoadTexture(HydroArcha_png);
    HydroArcha.mapAnimations[1] = GRRLIB_LoadTexture(HydroArcha2_png);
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
        if (hookStorage[0].active == 1)
        {
            GRRLIB_Rectangle(hookStorage[0].positionX, hookStorage[0].positionY, 20, 20, 0xFF0000FF, true);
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
