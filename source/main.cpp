#include <grrlib.h>
#include <gccore.h>
#include <grrmod.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include "Level.h"
#include "HydroArcha_png.h"



int main(int argc, char **argv)
{
    Level HydroArcha;

    GRRLIB_Init();
    GRRLIB_teximg* HydroArchaAnimation1 = GRRLIB_LoadTexture(HydroArcha_png);
    HydroArcha.mapAnimations[0] = HydroArchaAnimation1;

    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);
    WPAD_SetVRes(WPAD_CHAN_0, 640, 480);
    while(true)
    {
        WPAD_ScanPads();
        if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_HOME)
        {
            break;
        }
    }


    return 0;
}
