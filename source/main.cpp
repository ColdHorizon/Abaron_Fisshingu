#include <grrlib.h>
#include <gccore.h>
#include <grrmod.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include "Level.h"
#include "HydroArcha_png.h"
#include "HydroArcha2_png.h"



int main(int argc, char **argv)
{
    Level HydroArcha;
    HydroArcha.animationTimer = 0;
    HydroArcha.currentAnimation = 0;
    HydroArcha.maxAnimations = 1;

    GRRLIB_Init();
    GRRLIB_texImg* HydroArchaAnimation1 = GRRLIB_LoadTexture(HydroArcha_png);
    GRRLIB_texImg* HydroArchaAnimation2 = GRRLIB_LoadTexture(HydroArcha2_png);
    HydroArcha.mapAnimations[0] = HydroArchaAnimation1;
    HydroArcha.mapAnimations[1] = HydroArchaAnimation2;

    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);
    WPAD_SetVRes(WPAD_CHAN_0, 640, 480);
    while(true)
    {
        HydroArcha.animationTimer++;
        if (HydroArcha.animationTimer >= 120)
        {
            if (HydroArcha.currentAnimation == HydroArcha.maxAnimations)
            {
                HydroArcha.currentAnimation = 0;
            }
            else
            {
                HydroArcha.currentAnimation++;
            }
            HydroArcha.animationTimer = 0;
        }

        WPAD_ScanPads();
        GRRLIB_DrawImg(0, 0, HydroArcha.mapAnimations[HydroArcha.currentAnimation], 0, 1, 1, 0xFFFFFFFF);
        GRRLIB_Render();

        if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_HOME)
        {
            break;
        }
    }


    return 0;
}
