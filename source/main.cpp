#include <grrlib.h>
#include <gccore.h>
#include <grrmod.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include <cstdio>
#include <string>
#include "Level.h"
#include "FishIndex.h"
#include "Rod.h"
#include "Hook.h"
#include "Menu.h"
#include "GameState.h"
#include "GameScene.h"
#include "GameMenu.h"
#include "MenuState.h"
#include "MusicManager.h"
#include "LiquidAmmoniaSpots.h"
#include "LiquidAmmoniaBorders.h"
#include "Button.h"
#include "MenuPointer.h"
#include "HydroArcha_png.h"
#include "HydroArcha2_png.h"
#include "Uresk_png.h"
#include "YellowEyes_png.h"
#include "HydroArchaUnderwater_png.h"
#include "HydroArchaDec_png.h"
#include "Bubbles_png.h"
#include "FishingMeter_png.h"
#include "CaughtFishScene_png.h"
#include "CaughtFishSceneMonster_png.h"
#include "ArrowMarker_png.h"
#include "AvaliRod_png.h"
#include "Bobber_png.h"
#include "FishMarker_png.h"
#include "MonsterFishMarker_png.h"
#include "Button_png.h"
#include "ButtonInCheck_png.h"
#include "AButton_png.h"
#include "BButton_png.h"
#include "OneButton_png.h"
#include "TwoButton_png.h"
#include "HomeButton_png.h"
#include "WiiRemote_png.h"
#include "MinusButton_png.h"
#include "PlusButton_png.h"
#include "DPad_png.h"
#include "Border_png.h"
#include "MenuPointer_png.h"
#include "FreeMonoBold_ttf.h"
int debug = 0;
int idChoice =0;
int pauseControls =0;
Menu menu;
GameMenu gameMenu;
MenuState menuState;
FishIndex fishIndex;
Level HydroArcha;
Rod avaliRod;
Hook hookStorage[1];
GameState gameState;
GameScene gameScene;
MusicManager musicManager;
//load issues here
GRRLIB_ttfFont *debugFont;
GRRLIB_texImg* fishingMeter;
GRRLIB_texImg* caughtFishSceneTexture;
GRRLIB_texImg* caughtFishSceneMonsterTexture;
GRRLIB_texImg* arrowMarker;
GRRLIB_texImg* aButton;
GRRLIB_texImg* bButton;
GRRLIB_texImg* oneButton;
GRRLIB_texImg* twoButton;
GRRLIB_texImg* plusButton;
GRRLIB_texImg* minusButton;
GRRLIB_texImg* homeButton;
GRRLIB_texImg* wiiRemote;
GRRLIB_texImg* dPad;
GRRLIB_texImg* border;
GRRLIB_texImg* menuPointer;
void LoadMenuObjects()
{
    menuState.start =1;
    menuState.planetSelection =0;
    menuPointer = GRRLIB_LoadTexture(MenuPointer_png);
    GRRLIB_SetHandle(menuPointer,10,10);
    menu.menuScreen = GRRLIB_LoadTexture(Uresk_png);
    menu.planetStorage[0].id = 0;
    menu.planetStorage[0].positionX = 300;
    menu.planetStorage[0].positionY = 100;
    menu.planetStorage[0].sizeX = 44;
    menu.planetStorage[0].sizeY = 44;
    menu.planetStorage[0].text = "Yellow Eyes";
    menu.planetStorage[0].planetTexture = GRRLIB_LoadTexture(YellowEyes_png);
    menu.planetStorage[0].planetOverworld = GRRLIB_LoadTexture(HydroArcha_png);
    for(int i=0;i<4;i++)
    {
        menu.menuPointer[i].positionX = 300+menu.planetStorage[0].sizeX/2;
        menu.menuPointer[i].positionY = 100+menu.planetStorage[0].sizeY/2;
        switch(i)
        {
            case 1:
                menu.menuPointer[i].modifierX = menu.planetStorage[0].sizeX/2;
                menu.menuPointer[i].modifierY = -menu.planetStorage[0].sizeY;
            break;
            case 2:
                menu.menuPointer[i].modifierX = menu.planetStorage[0].sizeX/2;
                menu.menuPointer[i].modifierY = menu.planetStorage[0].sizeY/2;
            break;
            case 3:
                menu.menuPointer[i].modifierX = -menu.planetStorage[0].sizeX;
                menu.menuPointer[i].modifierY = menu.planetStorage[0].sizeY/2;
            break;
            default:
                menu.menuPointer[i].modifierX = -menu.planetStorage[0].sizeX;
                menu.menuPointer[i].modifierY = -menu.planetStorage[0].sizeY;
            break;
        }
    }
    aButton = GRRLIB_LoadTexture(AButton_png);
    bButton = GRRLIB_LoadTexture(BButton_png);
    plusButton = GRRLIB_LoadTexture(PlusButton_png);
    minusButton = GRRLIB_LoadTexture(MinusButton_png);
    oneButton = GRRLIB_LoadTexture(OneButton_png);
    twoButton = GRRLIB_LoadTexture(TwoButton_png);
    wiiRemote = GRRLIB_LoadTexture(WiiRemote_png);
    homeButton = GRRLIB_LoadTexture(HomeButton_png);
    dPad = GRRLIB_LoadTexture(DPad_png);
    border = GRRLIB_LoadTexture(Border_png);
}
void UnloadMenuObjects()
{
  GRRLIB_FreeTexture(menu.menuScreen);
  GRRLIB_FreeTexture(menu.planetStorage[0].planetTexture);
  GRRLIB_FreeTexture(menu.planetStorage[0].planetOverworld);
  GRRLIB_FreeTexture(aButton);
  GRRLIB_FreeTexture(bButton);
  GRRLIB_FreeTexture(plusButton);
  GRRLIB_FreeTexture(minusButton);
  GRRLIB_FreeTexture(oneButton);
  GRRLIB_FreeTexture(twoButton);
  GRRLIB_FreeTexture(homeButton);
  GRRLIB_FreeTexture(wiiRemote);
  GRRLIB_FreeTexture(dPad);
  GRRLIB_FreeTexture(border);
  GRRLIB_FreeTexture(menuPointer);
}
void UnloadLevelObjects()
{
    fishIndex.unloadImages();
    GRRLIB_FreeTexture(avaliRod.rodTexture);
    GRRLIB_FreeTexture(hookStorage[0].hookTexture);
    GRRLIB_FreeTexture(HydroArcha.fishMarker);
    GRRLIB_FreeTexture(HydroArcha.monsterFishMarker);
    GRRLIB_FreeTexture(HydroArcha.mapAnimations[0]);
    GRRLIB_FreeTexture(HydroArcha.mapAnimations[1]);
    GRRLIB_FreeTexture(HydroArcha.underwaterTexture);
    GRRLIB_FreeTexture(HydroArcha.levelDecorationTexture);
    //GRRLIB_FreeTexture(buttonTexturePause);
    //GRRLIB_FreeTexture(buttonTexturePauseCheck);
    //GRRLIB_FreeTexture(bubblesTexture);
    GRRLIB_FreeTexture(fishingMeter);
    GRRLIB_FreeTexture(caughtFishSceneTexture);
    GRRLIB_FreeTexture(caughtFishSceneMonsterTexture);
    GRRLIB_FreeTexture(arrowMarker);
    for (int i = 0; i < HydroArcha.maxFish; i++)
    {
        HydroArcha.fishStorage[i].active = 0;
    }
    hookStorage[0].reset();
}
void LoadLevelObjects()
{
    fishIndex.loadImages();
    gameState.playing = 1;
    gameState.pause = 0;
    gameState.hooked = 0;
    gameScene.topOfWater = 1;
    gameScene.underWater = 0;
    gameScene.caughtFish = 0;

    HydroArcha.levelIndex = 2;
    HydroArcha.animationTimer = 0;
    HydroArcha.currentAnimation = 0;
    HydroArcha.maxAnimations = 1;
    HydroArcha.maxLiquidAmmoniaSpots = 12;
    HydroArcha.maxLiquidAmmoniaBorders = 20;
    HydroArcha.fishTimer = 0;
    HydroArcha.maxFish = 10;
    hookStorage[0].active = 0;
    avaliRod.rodTexture = GRRLIB_LoadTexture(AvaliRod_png);
    hookStorage[0].hookTexture = GRRLIB_LoadTexture(Bobber_png);
    HydroArcha.fishMarker = GRRLIB_LoadTexture(FishMarker_png);
    HydroArcha.monsterFishMarker = GRRLIB_LoadTexture(MonsterFishMarker_png);
    HydroArcha.mapAnimations[0] = GRRLIB_LoadTexture(HydroArcha_png);
    HydroArcha.mapAnimations[1] = GRRLIB_LoadTexture(HydroArcha2_png);
    HydroArcha.underwaterTexture = GRRLIB_LoadTexture(HydroArchaUnderwater_png); 
    HydroArcha.levelDecorationTexture = GRRLIB_LoadTexture(HydroArchaDec_png);
    GRRLIB_texImg* buttonTexturePause = GRRLIB_LoadTexture(Button_png);
    GRRLIB_texImg* buttonTexturePauseCheck = GRRLIB_LoadTexture(ButtonInCheck_png);
    GRRLIB_texImg* bubblesTexture = GRRLIB_LoadTexture(Bubbles_png);
    HydroArcha.bubbles[0].bubbleTexture = bubblesTexture;
    HydroArcha.bubbles[0].positionX = 0;
    HydroArcha.bubbles[1].bubbleTexture = bubblesTexture;
    HydroArcha.bubbles[1].positionX = -640;
    HydroArcha.pauseButtons[0].id = 0;
    HydroArcha.pauseButtons[0].positionX = 320;
    HydroArcha.pauseButtons[0].positionY = 200;
    HydroArcha.pauseButtons[0].sizeX = 100;
    HydroArcha.pauseButtons[0].sizeY = 100;
    HydroArcha.pauseButtons[0].text = "Resume";
    HydroArcha.pauseButtons[0].buttonTexture =  buttonTexturePause;
    HydroArcha.pauseButtons[0].buttonTextureCheck =  buttonTexturePauseCheck;
    HydroArcha.pauseButtons[1].id = 1;
    HydroArcha.pauseButtons[1].positionX = 320;
    HydroArcha.pauseButtons[1].positionY = 300;
    HydroArcha.pauseButtons[1].sizeX = 100;
    HydroArcha.pauseButtons[1].sizeY = 100;
    HydroArcha.pauseButtons[1].text = "Quit";
    HydroArcha.pauseButtons[1].buttonTexture =  buttonTexturePause;
    HydroArcha.pauseButtons[1].buttonTextureCheck =  buttonTexturePauseCheck;
    
    fishingMeter = GRRLIB_LoadTexture(FishingMeter_png);
    caughtFishSceneTexture = GRRLIB_LoadTexture(CaughtFishScene_png);
    caughtFishSceneMonsterTexture = GRRLIB_LoadTexture(CaughtFishSceneMonster_png);
    arrowMarker = GRRLIB_LoadTexture(ArrowMarker_png);
    for (int i = 0; i < HydroArcha.maxFish; i++)
    {
        HydroArcha.fishStorage[i].initialise(fishIndex,HydroArcha.levelIndex);
    }
    

    LiquidAmmoniaSpot liquidAmmoniaSpotsRec[12] = {
        {0,318,142,43},{39,322,218,45},{70,326,313,54},{105,337,359,54},{121,349,410,56},
        {151,363,397,53},{195,371,411,52},{254,381,386,49},{350,430,291,8},{468,437,172,10},
        {506,447,134,8},{527,455,113,8}
    };

    for (int i = 0; i < HydroArcha.maxLiquidAmmoniaSpots; i++)
    {
        HydroArcha.liquidAmmoniaSpots[i] = liquidAmmoniaSpotsRec[i];
    }

    LiquidAmmoniaBorder liquidAmmoniaBordersRec[20] = {
        {0,298,142,20},{142,302,114,20},{256,306,127,20},{383,317,81,20},{464,329,67,20},
        {531,343,18,20},{548,351,58,20},{606,361,34,20},{0,361,39,20},{39,367,31,20},
        {70,380,35,20},{105,391,16,20},{121,405,30,20},{151,416,44,20},{195,423,59,20},
        {254,430,96,20},{350,438,118,20},{468,447,38,20},{506,455,21,20},{527,463,113,17}
    };

    for (int i = 0; i < HydroArcha.maxLiquidAmmoniaBorders; i++)
    {
        HydroArcha.liquidAmmoniaBorder[i] = liquidAmmoniaBordersRec[i];
    }
    
}

int main(int argc, char **argv)
{
    //add to level loading instead?
    srand(time(NULL));
    GRRLIB_Init();
    //sound start
    GRRMOD_Init(true);
    //sound end
    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);
    WPAD_SetVRes(WPAD_CHAN_0, 640, 480);
    WPADData* wiiMote = WPAD_Data(WPAD_CHAN_0);
    char wiiMoteAccelerationYReadings[16];
    char wiiMoteAccelerationXReadings[16];
    int catchingStage1=0;
    int reflexStage1 =0;
    //can cause errors?
    int fishInBattle = 0;
    debugFont = GRRLIB_LoadTTF(FreeMonoBold_ttf,FreeMonoBold_ttf_size);
    
    
    while(true)
    {
        WPAD_ScanPads();
        uword wiiMoteAccelerationY = wiiMote->accel.y;
        uword wiiMoteAccelerationX = wiiMote->accel.x;
        int wiiMoteAccelerationYInt = static_cast<int>(wiiMoteAccelerationY)-512;
        int wiiMoteAccelerationXInt = static_cast<int>(wiiMoteAccelerationX)-512;
        if(gameMenu.startMenu ==1)
        {
            if(gameMenu.startMenuCleaner==1)
            {
                idChoice =0;
                if(gameMenu.firstTime ==1)
                {
                    gameMenu.firstTime =0;
                   
                }
                else
                {
                    UnloadLevelObjects();
                    musicManager.unloadMusic();
                }
                gameMenu.startMenuCleaner= 0;
            }
            if(gameMenu.startMenuValueSystem ==1)
            {
                LoadMenuObjects();
                musicManager.ActivateMenuMusic();
                gameMenu.startMenuValueSystem = 0;
                
            }
            if(menuState.start ==1)
            {
                GRRLIB_DrawImg(0,0,menu.menuScreen,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(300-26,100,debugFont,"Abaron Fisshingu",26, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(300-26,200,debugFont,"Press A to Start",26, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(300-26,300,debugFont,"Press + to Instructions",26, 0xFFFFFFFF);
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_A)
                {
                    menuState.start =0;
                    menuState.planetSelection =1;
                }
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_PLUS)
                {
                    menuState.start =0;
                    menuState.instructionsAndCredits =1;
                }
            }
            else if(menuState.planetSelection ==1)
            {
                GRRLIB_DrawImg(0,0,menu.menuScreen,0,1,1,0xFFFFFFFF);
                GRRLIB_DrawImg(menu.planetStorage[0].positionX,menu.planetStorage[0].positionY,menu.planetStorage[0].planetTexture,0,1,1,0xFFFFFFFF);  
                GRRLIB_DrawImg(450,48,menu.planetStorage[0].planetOverworld,0,0.2,0.2,0xFFFFFFFF);
                GRRLIB_DrawImg(440,36,border,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(476-26,150,debugFont,menu.planetStorage[0].text.c_str(),16, 0xFFFFFFFF);
                GRRLIB_DrawImg(15,440,dPad,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(40,440,debugFont,"Choose The Planet",16, 0xFFFFFFFF);
                GRRLIB_DrawImg(225,440,aButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(250,440,debugFont,"Confirm The Planet",16, 0xFFFFFFFF);
                GRRLIB_DrawImg(435,440,bButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(455,440,debugFont,"Return To Start",16, 0xFFFFFFFF);
                for(int i=0;i<4;i++)
                {
                    GRRLIB_DrawImg(menu.menuPointer[i].positionX+menu.menuPointer[i].modifierX,menu.menuPointer[i].positionY+menu.menuPointer[i].modifierY,menuPointer,menu.menuPointer[i].rotation,1,1,0xFFFFFFFF);
                    menu.menuPointer[i].changeRotation();
                }
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_A)
                {
                    pauseControls =1;
                    gameMenu.startGame();
                }
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_B)
                {
                    menuState.start =1;
                    menuState.planetSelection =0;
                }
            }
            else if(menuState.instructionsAndCredits ==1)
            {
                GRRLIB_PrintfTTF(280,80,debugFont,"Instructions",16, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,120,aButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,120,debugFont,"Launch the hook and reel the fish",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,150,bButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,150,debugFont,"Use to start catching a fish",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,180,dPad,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,180,debugFont,"Move your fishing rod",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,210,oneButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,210,debugFont,"Retract your hook",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,240,twoButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,240,debugFont,"Currently does Nothing",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,270,plusButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,270,debugFont,"Pauses the game",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,300,minusButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,300,debugFont,"Pauses the game",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,330,homeButton,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,330,debugFont,"Quit the game",12, 0xFFFFFFFF);

                GRRLIB_DrawImg(50,360,wiiRemote,0,1,1,0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,360,debugFont,"Pull the remote up when a fish got your hook",12, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(75,370,debugFont,"Swipe your remote left and right to fight against the fish moves(the arrows)",12, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(50,390,debugFont,"Credits to Beyond, MegaDestruction and Technicolor Combustion for the Music",12, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(50,420,debugFont,"Made in GRRLIB",12, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(50,450,debugFont,"Press B to go back",16, 0xFFFFFFFF);
                
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_B)
                {
                    menuState.start =1;
                    menuState.instructionsAndCredits =0;
                }
            }
        }
        if(gameMenu.inGame ==1)
        {
            if(gameMenu.inGameCleaner ==1)
            {   
                idChoice =0;
                UnloadMenuObjects();
                musicManager.unloadMusic();
                gameMenu.inGameCleaner =0;
            }
            if(gameMenu.inGameValueSystem ==1)
            {
                LoadLevelObjects();
                musicManager.ActivateGameMusic();
                gameMenu.inGameValueSystem = 0;
            }
            if(gameScene.topOfWater ==1)
            {
                if(musicManager.changeMusic==1)
                {
                    musicManager.unloadMusic();
                    musicManager.ActivateGameMusic();
                    musicManager.changeMusic =0;
                }
                if(gameState.caught ==1)
                {
                    gameState.currentStateCaught();
                }
                sprintf(wiiMoteAccelerationYReadings,"%d",wiiMoteAccelerationYInt);
                sprintf(wiiMoteAccelerationXReadings,"%d",wiiMoteAccelerationXInt);
                HydroArcha.animationChange();
                if(gameState.playing==1)
                {
                    HydroArcha.timer();
                }
                if(gameState.playing ==1)
                {
                    for(int i=0;i<HydroArcha.maxFish;i++)
                    {
                        if(HydroArcha.fishStorage[i].catchable ==1)
                        {
                            //upgrade system in future
                            if(wiiMoteAccelerationYInt <= -70 && catchingStage1 ==1 && WPAD_ButtonsHeld(WPAD_CHAN_0) & WPAD_BUTTON_B)
                            {
                                catchingStage1 =0;
                                gameState.playing =0;
                                gameState.hooked =1;
                                HydroArcha.fishStorage[i].catchable = 0;
                                HydroArcha.fishStorage[i].fighting = 1;
                                //should you reset it after a catch
                                fishInBattle = i;
                            }
                            else if(wiiMoteAccelerationYInt >= -30)
                            {
                                catchingStage1 =1;
                            }
                        }
                        if(HydroArcha.fishStorage[i].active ==1)
                        {
                            HydroArcha.fishStorage[i].Act(HydroArcha,hookStorage[0],fishIndex);
                        }
                    }
                }
                GRRLIB_DrawImg(0, 0, HydroArcha.mapAnimations[HydroArcha.currentAnimation], 0, 1, 1, 0xFFFFFFFF);
                if (debug == 1)
                {
                    for (int i = 0; i < HydroArcha.maxLiquidAmmoniaSpots; i++)
                    {
                        GRRLIB_Rectangle(HydroArcha.liquidAmmoniaSpots[i].positionX, HydroArcha.liquidAmmoniaSpots[i].positionY, HydroArcha.liquidAmmoniaSpots[i].sizeX, HydroArcha.liquidAmmoniaSpots[i].sizeY, 0x0000FFFF, true);
                    }
                    for(int i=0; i < HydroArcha.maxLiquidAmmoniaBorders;i++)
                    {
                        GRRLIB_Rectangle(HydroArcha.liquidAmmoniaBorder[i].positionX,HydroArcha.liquidAmmoniaBorder[i].positionY,HydroArcha.liquidAmmoniaBorder[i].sizeX,HydroArcha.liquidAmmoniaBorder[i].sizeY,0xFF0000FF,true);
                    }
                }
                for(int i=0;i<HydroArcha.maxFish;i++)
                {
                    if(HydroArcha.fishStorage[i].active==1)
                    {
                        if(debug==1)
                        {
                        GRRLIB_Rectangle(HydroArcha.fishStorage[i].positionX,HydroArcha.fishStorage[i].positionY,HydroArcha.fishStorage[i].sizeX,HydroArcha.fishStorage[i].sizeY,0x000000FF,true);
                        }
                        else
                        {
                            if(HydroArcha.fishStorage[i].monster ==1)
                            {
                                GRRLIB_DrawImg(HydroArcha.fishStorage[i].positionX,HydroArcha.fishStorage[i].positionY,HydroArcha.monsterFishMarker,0, 1, 1, 0xFFFFFFFF);
                            }
                            else{
                                GRRLIB_DrawImg(HydroArcha.fishStorage[i].positionX,HydroArcha.fishStorage[i].positionY,HydroArcha.fishMarker,0, 1, 1, 0xFFFFFFFF);
                            }
                        }
                    }
                }
                if (hookStorage[0].active == 1)
                {   int visibleHook =1;
                    if(gameState.playing ==1)
                    {
                        if((WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_1)&& hookStorage[0].placed==1)
                        {
                            hookStorage[0].reset();
                        }
                        if (hookStorage[0].positionZ >= 0)
                        {
                            hookStorage[0].LaunchingHook();
                        }
                        else
                        {
                            hookStorage[0].CollidingInAmmonia(HydroArcha.liquidAmmoniaSpots,HydroArcha.liquidAmmoniaBorder, HydroArcha.maxLiquidAmmoniaSpots,HydroArcha.maxLiquidAmmoniaBorders);
                        }     
                        for(int i=0;i<HydroArcha.maxFish;i++)
                        {
                            if(HydroArcha.fishStorage[i].catchable==1)
                            {
                                visibleHook =0;
                            }
                        }
                    }
                    else if(gameState.hooked ==1)
                    {
                        visibleHook =0;
                    }
                    if(visibleHook ==1)
                    {
                        GRRLIB_DrawImg(hookStorage[0].positionX, hookStorage[0].positionY, hookStorage[0].hookTexture, 0,hookStorage[0].sizeX/20.0f,hookStorage[0].sizeY/20.0f, 0xFFFFFFFF);
                    }
                }
                GRRLIB_DrawImg(avaliRod.positionX, avaliRod.positionY, avaliRod.rodTexture, 0, 1.5, 1.5, 0xFFFFFFFF);
                if(debug==1)
                {
                    GRRLIB_PrintfTTF(50, 50, debugFont, wiiMoteAccelerationYReadings , 22, 0xFFFFFFFF);
                    GRRLIB_PrintfTTF(50, 100, debugFont, wiiMoteAccelerationXReadings , 22, 0xFFFFFFFF);
                }
                if(gameState.hooked==1)
                {
                    GRRLIB_PrintfTTF(300-26,200,debugFont,"Hit!!!",26, 0xFFFFFFFF);
                    gameScene.changeSceneWater(musicManager);
                }
                if(gameState.pause ==1)
                {
                    
                    GRRLIB_PrintfTTF(300-26,100,debugFont,"Paused",26, 0xFFFFFFFF);
                    for(int i=0;i < 2;i++)
                    {
                        if(idChoice == i)
                        {
                            GRRLIB_DrawImg(HydroArcha.pauseButtons[i].positionX-HydroArcha.pauseButtons[i].sizeX/2,HydroArcha.pauseButtons[i].positionY,HydroArcha.pauseButtons[i].buttonTextureCheck,0,1,1,0xFFFFFFFF);
                        }
                        else
                        {
                            GRRLIB_DrawImg(HydroArcha.pauseButtons[i].positionX-HydroArcha.pauseButtons[i].sizeX/2,HydroArcha.pauseButtons[i].positionY,HydroArcha.pauseButtons[i].buttonTexture,0,1,1,0xFFFFFFFF);
                        }
                        GRRLIB_PrintfTTF((HydroArcha.pauseButtons[i].positionX+HydroArcha.pauseButtons[i].sizeX/6)-7*HydroArcha.pauseButtons[i].text.length(),
                        HydroArcha.pauseButtons[i].positionY+HydroArcha.pauseButtons[i].sizeY/8,debugFont,HydroArcha.pauseButtons[i].text.c_str(),14, 0xFFFFFFFF);
                    }                
                    if(WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_DOWN)
                    {
                        if(idChoice < 1)
                        {
                            idChoice +=1;
                        }
                    }
                    if(WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_UP)
                    {
                        if(idChoice > 0)
                        {
                            idChoice -=1;
                        }
                    }
                    if(WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_A)
                    {
                        switch(idChoice)
                        {
                            case 0:
                                pauseControls =1;
                                gameState.pause =0;
                                gameState.playing =1;
                            break;
                            case 1:
                                gameMenu.quitGame();
                            break;
                        }
                    }
                }
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_PLUS || WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_MINUS)
                {
                    if(gameState.hooked ==0)
                    {
                        if(gameState.pause ==1)
                        {
                            gameState.pause =0;
                            gameState.playing =1;
                        }
                        else
                        {
                            gameState.pause =1;
                            gameState.playing =0;
                        }
                    }
                }
                if(gameState.playing ==1)
                {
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
                        if(pauseControls ==0)
                        {
                            hookStorage[0].positionX = avaliRod.positionX+65;
                            hookStorage[0].positionY = avaliRod.positionY;
                            hookStorage[0].active = 1;
                        }
                    }
                }
            }
            else if(gameScene.underWater ==1)
            {
                if(musicManager.changeMusic ==1)
                {
                    musicManager.unloadMusic();
                    if(HydroArcha.fishStorage[fishInBattle].monster ==1)
                    {
                        musicManager.ActivateMonsterMusic();
                    }
                    else
                    {
                        musicManager.ActivateBattleMusic();
                    }
                    musicManager.changeMusic =0;
                }
                if(gameState.hooked ==1)
                {
                    gameState.currentStateHooked();
                }
                if(gameState.playing ==1)
                {
                    HydroArcha.fishStorage[fishInBattle].actInBattle(hookStorage[0],gameScene,avaliRod,fishIndex,HydroArcha.levelIndex,musicManager);
                }
                GRRLIB_DrawImg(0, 0, HydroArcha.underwaterTexture, 0, 1, 1, 0xFFFFFFFF);
                //the line is not perfect(gonna have to make it more quality in the future)
                if(HydroArcha.fishStorage[fishInBattle].flipX == -1)
                {
                    GRRLIB_Rectangle(HydroArcha.fishStorage[fishInBattle].positionX+HydroArcha.fishStorage[fishInBattle].flipSizeX-5,0,5,240+HydroArcha.fishStorage[fishInBattle].underwaterSizeY/2,0xFFFFFFBB,true);
                }
                else
                {
                    GRRLIB_Rectangle(HydroArcha.fishStorage[fishInBattle].positionX+5,0,5,240+HydroArcha.fishStorage[fishInBattle].underwaterSizeY/2,0xFFFFFFBB,true);
                }
                GRRLIB_DrawImg(HydroArcha.fishStorage[fishInBattle].positionX, 240, HydroArcha.fishStorage[fishInBattle].fishTexture, 0, HydroArcha.fishStorage[fishInBattle].flipX, HydroArcha.fishStorage[fishInBattle].underwaterSizeMulti, 0xFFFFFFFF);
                GRRLIB_DrawImg(0, 380, HydroArcha.levelDecorationTexture, 0, 1, 1, 0xFFFFFFFF);
                GRRLIB_DrawImg(160,330,fishingMeter,0, 1, 1, 0xFFFFFFFF);
                if(HydroArcha.fishStorage[fishInBattle].currentResistance>=HydroArcha.fishStorage[fishInBattle].maxResistance)
                {
                    GRRLIB_Rectangle(219,336,202,40,0xFF0000FF,true);
                }
                else if(HydroArcha.fishStorage[fishInBattle].currentResistance<=0)
                {
                    GRRLIB_Rectangle(219,336,0,40,0x00FF00FF,true);
                }
                else
                {
                    GRRLIB_Rectangle(219,336,202*(float)HydroArcha.fishStorage[fishInBattle].currentResistance/HydroArcha.fishStorage[fishInBattle].maxResistance,40,0x00FF00FF,true);
                }
                if(gameState.playing==1)
                {
                    if(HydroArcha.fishStorage[fishInBattle].reflexActive ==1)
                    {
                        if(HydroArcha.fishStorage[fishInBattle].reflexSide == 0)
                        {
                            if(wiiMoteAccelerationXInt <= -70 && reflexStage1 ==1)
                            {
                                HydroArcha.fishStorage[fishInBattle].resetReflex();
                            }
                            else if(wiiMoteAccelerationXInt >= -50)
                            {
                                reflexStage1 =1;
                            }
                            GRRLIB_DrawImg(40, 240, arrowMarker, 0, 1, 1, 0xFFFFFFFF);
                        }
                        else
                        {
                            if(wiiMoteAccelerationXInt >= 70 && reflexStage1 ==1)
                            {
                                HydroArcha.fishStorage[fishInBattle].resetReflex();
                            }
                            else if(wiiMoteAccelerationXInt <= 50)
                            {
                                reflexStage1 =1;
                            }        
                            GRRLIB_DrawImg(600, 240, arrowMarker, 0, -1, 1, 0xFFFFFFFF);
                        }
                    }
                }
                GRRLIB_DrawImg(HydroArcha.bubbles[0].positionX,0,HydroArcha.bubbles[0].bubbleTexture,0,1,1,0xFFFFFFFF);
                GRRLIB_DrawImg(HydroArcha.bubbles[1].positionX,0,HydroArcha.bubbles[1].bubbleTexture,0,1,1,0xFFFFFFFF);
                if(gameState.playing==1)
                {
                    HydroArcha.moveBubbles();
                }
                if(gameState.pause ==1)
                {
                    GRRLIB_PrintfTTF(300-26,100,debugFont,"Paused",26, 0xFFFFFFFF);
                    for(int i=0;i < 2;i++)
                    {
                        if(idChoice == i)
                        {
                            GRRLIB_DrawImg(HydroArcha.pauseButtons[i].positionX-HydroArcha.pauseButtons[i].sizeX/2,HydroArcha.pauseButtons[i].positionY,HydroArcha.pauseButtons[i].buttonTextureCheck,0,1,1,0xFFFFFFFF);
                        }
                        else
                        {
                            GRRLIB_DrawImg(HydroArcha.pauseButtons[i].positionX-HydroArcha.pauseButtons[i].sizeX/2,HydroArcha.pauseButtons[i].positionY,HydroArcha.pauseButtons[i].buttonTexture,0,1,1,0xFFFFFFFF);
                        }
                        GRRLIB_PrintfTTF((HydroArcha.pauseButtons[i].positionX+HydroArcha.pauseButtons[i].sizeX/6)-7*HydroArcha.pauseButtons[i].text.length(),
                        HydroArcha.pauseButtons[i].positionY+HydroArcha.pauseButtons[i].sizeY/8,debugFont,HydroArcha.pauseButtons[i].text.c_str(),14, 0xFFFFFFFF);
                    }                
                    if(WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_DOWN)
                    {
                        if(idChoice < 1)
                        {
                            idChoice +=1;
                        }
                    }
                    if(WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_UP)
                    {
                        if(idChoice > 0)
                        {
                            idChoice -=1;
                        }
                    }
                    if(WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_A)
                    {
                        switch(idChoice)
                        {
                            case 0:
                                pauseControls =1;
                                gameState.pause =0;
                                gameState.playing =1;
                            break;
                            case 1:
                                gameMenu.quitGame();
                            break;
                        }
                    }
                }
                if(gameState.caught==1)
                {
                    GRRLIB_PrintfTTF(300-26,200,debugFont,"Caught!!!",26, 0xFFFFFFFF);
                    gameScene.changeSceneCaught(musicManager);
                }
                if(gameState.playing==1)
                {
                    if (WPAD_ButtonsHeld(WPAD_CHAN_0) & WPAD_BUTTON_A)
                    {
                        HydroArcha.fishStorage[fishInBattle].currentResistance+=3;
                        avaliRod.reeling =1;
                        HydroArcha.fishStorage[fishInBattle].currentFishHealth--;
                        HydroArcha.fishStorage[fishInBattle].checkFishHealth(hookStorage[0],gameState,fishIndex,HydroArcha.levelIndex);
                    }
                    else
                    {
                        avaliRod.reeling =0;
                    }
                }
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_PLUS || WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_MINUS)
                {
                    if(gameState.caught ==0)
                    {
                        if(gameState.pause ==1)
                        {
                            gameState.pause =0;
                            gameState.playing =1;
                        }
                        else
                        {
                            gameState.pause =1;
                            gameState.playing =0;
                        }
                    }
                }
            }
            else if(gameScene.caughtFish == 1)
            {
                if(HydroArcha.fishStorage[fishInBattle].monster==1)
                {
                    GRRLIB_DrawImg(0, 0, caughtFishSceneMonsterTexture, 0, 1, 1, 0xFFFFFFFF);
                }
                else
                {
                    GRRLIB_DrawImg(0, 0, caughtFishSceneTexture, 0, 1, 1, 0xFFFFFFFF);
                }
                GRRLIB_DrawImg(320-(HydroArcha.fishStorage[fishInBattle].underwaterSizeX/2), 240, HydroArcha.fishStorage[fishInBattle].fishTexture, 0, HydroArcha.fishStorage[fishInBattle].underwaterSizeMulti, HydroArcha.fishStorage[fishInBattle].underwaterSizeMulti, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(265, 70, debugFont, HydroArcha.fishStorage[fishInBattle].fishName.c_str(), 20, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(265, 30, debugFont, "Caught", 32, 0xFFFFFFFF);
                GRRLIB_PrintfTTF(190, 430, debugFont, "Press A to continue", 22, 0xFFFFFFFF);
                if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_A)
                {
                    gameScene.timer = 120;
                    gameScene.changeSceneCaught(musicManager);
                    HydroArcha.fishStorage[fishInBattle].reset(hookStorage[0],fishIndex,HydroArcha.levelIndex);
                }      
            }
            
            
        }
        GRRLIB_Render();
        if (WPAD_ButtonsDown(WPAD_CHAN_0) & WPAD_BUTTON_HOME)
        {
            break;
        }
        pauseControls =0;
    }
        

    return 0;
}
