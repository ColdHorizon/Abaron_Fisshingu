#ifndef FISH_H
#define FISH_H

#include <grrlib.h>
#include <cstdlib>
#include <string>
#include "Hook.h"
#include "GameScene.h"
#include "GameState.h"
#include "MusicManager.h"
#include "Rod.h"

class Fish {
public:
    std::string fishName;
    int positionX;
    int positionY;
    int flipX = 0;
    int flipSizeX;
    int sizeX = 20;
    int sizeY = 20;
    int speed = 5;
    int movementTimer = 0;
    int active = 0;
    int attractionChance;
    int attracted = 0;
    int lured = 0;
    int luredTimer = std::rand() % 20 + 120;
    int catchable = 0;
    int catchTimer = 60;
    int fighting = 0;
    int activeTime;

    int fightingActTime = 0;
    int swimmingPosition =0;
    int underwaterSizeMulti;
    int underwaterSizeX;
    int underwaterSizeY;
    int currentMode = std::rand() % 3;
    int fishPowerActionTimer;

    float fishPowerActionPassive1;
    float fishPowerActionPassive2;
    float fishPowerActionPassive3;
    float fishPowerActionPassive4;
    float fishPowerActionPassive5;
    float fishPowerActionPassive6;

    float fishPowerActionNeutral1;
    float fishPowerActionNeutral2;
    float fishPowerActionNeutral3;
    float fishPowerActionNeutral4;
    float fishPowerActionNeutral5;
    float fishPowerActionNeutral6;

    float fishPowerActionAgressive1;
    float fishPowerActionAgressive2;
    float fishPowerActionAgressive3;
    float fishPowerActionAgressive4;
    float fishPowerActionAgressive5;
    float fishPowerActionAgressive6;

    float fishPowerActionDecrease = 0.20;

    float currentResistance =std::rand() % 25 + 25;
    float maxResistance = 100;

    //change values?
    int CurrentlineBreakTimerReseter =0;
    int lineBreakTimerReseter = 20;
    int lineBreakCurrentTimer =0;
    int lineBreakTimer = 20;
    int currentReflexTimer = 120;
    int maxReflexTimer = 120;
    int reflexChance;
    int reflexSide = std::rand() % 2;
    int reflexActive = 0;
    int lineConsequence = 10;

    int currentFishHealth = 500;

    int monster;
    GRRLIB_texImg* fishTexture;

    //make better movement
    template <typename FishIndex>
    void initialise(FishIndex& fishIndex,int levelIndex)
    {
        fishIndex.addFishStats(*this,levelIndex);
        movementTimer = 0;
        attracted = 0;
        lured = 0;
        luredTimer = std::rand() % 20 + 120;
        catchable = 0;
        catchTimer = 60;
        fighting = 0;
        fightingActTime = 0;
        lineBreakCurrentTimer =0;
        CurrentlineBreakTimerReseter =0;
        currentResistance =std::rand() % 25 + 25;
        currentMode = std::rand() % 3;
        fishPowerActionTimer = 60;
        reflexSide = std::rand() % 2;
        currentReflexTimer = maxReflexTimer;
        reflexActive = 0;
        currentFishHealth = 500;
    }
    template <typename Level, typename FishIndexType>
    void Act(Level& level, Hook& hook, FishIndexType& fishIndex)
    {
        if(activeTime <= 0)
        {
            resetOnlyFish(fishIndex, level.levelIndex);
            return;
        }
        decreaseActiveTimer();
        if(catchable == 1 && fighting == 0)
        {
            if(hook.active==1)
            {
                if(catchTimer ==0)
                {
                    reset(hook, fishIndex, level.levelIndex);
                }
                catchTimer--;
            }
            else
            {
                resetOnlyFish(fishIndex, level.levelIndex);
            }
        }
        else if(lured == 1 && hook.active ==1)
        {
            if(luredTimer == 0)
            {
                catchable =1;
                lured =0;
            }
            else
            {
                luredTimer--;
            }
        }
        else if(lured == 1 && hook.active ==0)
        {
            lured = 0;
            luredTimer = std::rand() % 20 + 120;
        }
        else if(fighting ==0)
        {
            Move(level,hook);
        }
    }
    void decreaseActiveTimer()
    {
        if(attracted ==0)
        {
            activeTime--;
        }
    }
    template <typename Level>
    int OnlyCatchableFish(Level& level)
    {
        for(int i = 0;i<level.maxFish;i++)
        {
            if(level.fishStorage[i].lured ==1 || level.fishStorage[i].catchable ==1)
            {
                return 0;
            }
        }
        return 1;

    }
    template <typename Level>   
    void Move(Level& level, Hook& hook)
    {   
        if(movementTimer >= 10)
        {
            int movementDirection = checkFishAndHookDistance(level,hook);
            for(int i =0;i < 3;i++)
            {
                if (movementDirection == 0 &&
                level.checkFishLiquidAmmoniaBordersCollisions(positionX - speed, positionY - speed, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX - speed, positionY - speed)==1)
                {
                    positionX -= speed;
                    positionY -= speed;
                    movementTimer =0;
                    break;
                }
                else if (movementDirection == 1 &&
                level.checkFishLiquidAmmoniaBordersCollisions(positionX - speed, positionY, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX - speed, positionY)==1)
                {
                    positionX -= speed;
                    movementTimer =0;
                    break;
                }
                else if (movementDirection == 2 &&
                level.checkFishLiquidAmmoniaBordersCollisions(positionX - speed, positionY + speed, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX - speed, positionY + speed)==1)
                {
                    positionX -= speed;
                    positionY += speed;
                    movementTimer =0;
                    break;
                }
                else if (movementDirection == 3 &&
                        level.checkFishLiquidAmmoniaBordersCollisions(positionX, positionY + speed, sizeX, sizeY) == 0
                    && checkIfFishGoingOutsideTheBox(positionX, positionY + speed)==1)
                {
                    positionY += speed;
                    movementTimer =0;
                    break;
                }
                else if (movementDirection == 4 &&
                        level.checkFishLiquidAmmoniaBordersCollisions(positionX + speed, positionY + speed, sizeX, sizeY) == 0
                    && checkIfFishGoingOutsideTheBox(positionX + speed, positionY + speed)==1)
                {
                    positionX += speed;
                    positionY += speed;
                    movementTimer =0;
                    break;
                }
                else if (movementDirection == 5 &&
                        level.checkFishLiquidAmmoniaBordersCollisions(positionX + speed, positionY, sizeX, sizeY) == 0
                    && checkIfFishGoingOutsideTheBox(positionX + speed, positionY)==1)
                {
                    positionX += speed;
                    movementTimer =0;
                    break;
                }
                else if (movementDirection == 6 &&
                level.checkFishLiquidAmmoniaBordersCollisions(positionX + speed, positionY - speed, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX + speed, positionY - speed)==1)
                {
                    positionX += speed;
                    positionY -= speed;
                    movementTimer =0;
                    break;
                }
                else if (movementDirection == 7 &&
                level.checkFishLiquidAmmoniaBordersCollisions(positionX, positionY - speed, sizeX, sizeY) == 0
                && checkIfFishGoingOutsideTheBox(positionX, positionY - speed)==1)
                {
                    positionY -= speed;
                    movementTimer =0;
                    break;
                }
                else if(movementDirection == 8)
                {
                    movementTimer = 0;
                    break;
                }
                switch(movementDirection)
                {
                    case 0:
                    movementDirection =1;
                break;
                case 1:
                    movementDirection =2;
                break;
                case 2:
                    movementDirection =0;
                break;
                case 3:
                    movementDirection =8;
                break;
                case 4:
                    movementDirection =5;
                break;
                case 5:
                    movementDirection =6;
                break;
                case 6:
                    movementDirection =4;
                break;
                case 7:
                    movementDirection =8;
                break;
                default:
                    movementDirection =8;
                break;
                }
                
            }
            
        }
        movementTimer++;
    }
    template <typename Level>
    int checkFishAndHookDistance(Level& level,Hook& hook)
    {
        if(hook.placed ==1)
        {
            int codeNumber = 0;
            if(GRRLIB_RectOnRect(positionX + sizeX / 4,positionY + sizeY / 4,sizeX / 2,sizeY / 2,hook.positionX,hook.positionY,hook.sizeX,hook.sizeY)&& attracted == 1 && OnlyCatchableFish(level)==1)
            {
                lured = 1;
                return 8;
            }
            if(GRRLIB_RectOnRect(hook.positionX-hook.secondMagnetSize/2,hook.positionY-hook.secondMagnetSize/2,hook.secondMagnetSize,hook.secondMagnetSize,positionX,positionY,sizeX,sizeY))
            {
                testAttraction(1);
                if(attracted == 1)
                {
                    if(positionX > hook.positionX) 
                    {
                        codeNumber +=1;
                    }
                    else if(positionX < hook.positionX) 
                    {
                        codeNumber +=2;
                    }
                    else 
                    {
                        codeNumber +=3;
                    }
                    if(positionY > hook.positionY) 
                    {
                        codeNumber +=10;
                    }
                    else if(positionY < hook.positionY) 
                    {
                        codeNumber +=20;
                    }
                    else 
                    {
                        codeNumber +=30;
                    }
                }
                else
                {
                    return std::rand() % 9;
                }
            }
            else if(GRRLIB_RectOnRect(hook.positionX-hook.firstMagnetSize/2,hook.positionY-hook.firstMagnetSize/2,hook.firstMagnetSize,hook.firstMagnetSize,positionX,positionY,sizeX,sizeY))
            {
                testAttraction(2);
                if(attracted == 1)
                {
                    if(positionX > hook.positionX) 
                    {
                        codeNumber +=1;
                    }
                    else if(positionX < hook.positionX) 
                    {
                        codeNumber +=2;
                    }
                    else 
                    {
                        codeNumber +=3;
                    }
                    if(positionY > hook.positionY) 
                    {
                        codeNumber +=10;
                    }
                    else if(positionY < hook.positionY) 
                    {
                        codeNumber +=20;
                    }
                    else 
                    {
                        codeNumber +=30;
                    }
                }
                else
                {
                    return std::rand() % 9;
                }
            }
            else
            {
                return std::rand() % 9;
            }

            switch(codeNumber)
            {
                case 11:
                    return 0;
                break;
                case 12:
                    return 6;
                break;
                case 13:
                    return 7;
                break;
                case 21:
                    return 2;
                break;
                case 22:
                    return 4;
                break;
                case 23:
                    return 3;
                break;
                case 31:
                    return 1;
                break;
                case 32:
                    return 5;
                break;
                case 33:
                    return 8;
                break;
                default:
                    return std::rand() % 9;
                break;
                
                
            }
            
        }
        attracted = 0;
        return std::rand() % 9;
    }
    void testAttraction(int modifier)
    {
        int chance = std::rand() % (attractionChance * modifier);
        if(chance == 0)
        {
            attracted =1;
        }
    }
    template <typename FishIndexType>
    void actInBattle(Hook& hook,GameScene& gameScene,Rod& rod,FishIndexType& fishIndex,int levelIndex,MusicManager& musicManager)
    {
        actInBattleMovement();
        actInBattleResistance();
        reflex();
        testResistance(hook,gameScene,rod,fishIndex,levelIndex,musicManager);
    }
    void actInBattleMovement()
    {
        if(fightingActTime <= 0)
        {
            int typeOfAct = std::rand() % 6;
            switch(typeOfAct)
            {
                case 1:
                    fightingActTime = 5;
                    flipX = -underwaterSizeMulti;
                    swimmingPosition = 2;
                break;
                case 2:
                    fightingActTime = 5;
                    flipX = underwaterSizeMulti;
                    swimmingPosition = -2;
                break;
                case 3:
                    fightingActTime = 10;
                    flipX = -underwaterSizeMulti;
                    swimmingPosition = 2;
                break;
                case 4:
                    fightingActTime = 10;
                    flipX = underwaterSizeMulti;
                    swimmingPosition = -2;
                break;
                case 5:
                    fightingActTime = 15;
                    flipX = -underwaterSizeMulti;
                    swimmingPosition = 2;
                break;
                default:
                    fightingActTime = 15;
                    flipX = underwaterSizeMulti;
                    swimmingPosition = -2;
                break;
            }

        }
        else
        {
            if((positionX>0 && swimmingPosition<0) || (positionX<640-underwaterSizeX && swimmingPosition>0))
            {
                positionX += swimmingPosition;
            }
        fightingActTime--;
        }
    }
    void actInBattleResistance()
    {
        int action = std::rand() % 6;
        if(fishPowerActionTimer <= 0){
            currentMode = std::rand() % 3;
        }
        switch(currentMode)
        {
            case 1:
                switch(action)
                {
                    case 1:
                        currentResistance += fishPowerActionPassive1 - fishPowerActionDecrease;
                    break;
                    case 2:
                        currentResistance += fishPowerActionPassive2 - fishPowerActionDecrease;
                    break;
                    case 3:
                        currentResistance += fishPowerActionPassive3 - fishPowerActionDecrease;
                    break;
                    case 4:
                        currentResistance += fishPowerActionPassive4 - fishPowerActionDecrease;
                    break;
                    case 5:
                        currentResistance += fishPowerActionPassive5 - fishPowerActionDecrease;
                    break;
                    default:
                        currentResistance += fishPowerActionPassive6 - fishPowerActionDecrease;
                    break;
                }  
            break;
            case 2:
                switch(action)
                {
                    case 1:
                        currentResistance += fishPowerActionNeutral1 - fishPowerActionDecrease;
                    break;
                    case 2:
                        currentResistance += fishPowerActionNeutral2 - fishPowerActionDecrease;
                    break;
                    case 3:
                        currentResistance += fishPowerActionNeutral3 - fishPowerActionDecrease;
                    break;
                    case 4:
                        currentResistance += fishPowerActionNeutral4 - fishPowerActionDecrease;
                    break;
                    case 5:
                        currentResistance += fishPowerActionNeutral5 - fishPowerActionDecrease;
                    break;
                    default:
                        currentResistance += fishPowerActionNeutral6 - fishPowerActionDecrease;
                    break;
                }  
            break;
            default:
                switch(action)
                {
                    case 1:
                        currentResistance += fishPowerActionAgressive1 - fishPowerActionDecrease;
                    break;
                    case 2:
                        currentResistance += fishPowerActionAgressive2 - fishPowerActionDecrease;
                    break;
                    case 3:
                        currentResistance += fishPowerActionAgressive3 - fishPowerActionDecrease;
                    break;
                    case 4:
                        currentResistance += fishPowerActionAgressive4 - fishPowerActionDecrease;
                    break;
                    case 5:
                        currentResistance += fishPowerActionAgressive5 - fishPowerActionDecrease;
                    break;
                    default:
                        currentResistance += fishPowerActionAgressive6 - fishPowerActionDecrease;
                    break;
                }  
            break;
        }
    
        fishPowerActionTimer--;
    }
    template <typename FishIndexType>
    void testResistance(Hook& hook,GameScene& gameScene,Rod& rod,FishIndexType& fishIndex,int levelIndex,MusicManager& musicManager)
    {
        if((currentResistance > maxResistance && rod.reeling ==1) || (currentResistance < 0 && rod.reeling ==0))
        {
            lineBreakCurrentTimer++;
        }
        if(lineBreakCurrentTimer >= lineBreakTimer)
        {
            gameScene.timer = 120;
            gameScene.changeSceneWater(musicManager);
            reset(hook,fishIndex,levelIndex);
        }
        if(CurrentlineBreakTimerReseter>= lineBreakTimerReseter)
        {
            lineBreakCurrentTimer--;
            CurrentlineBreakTimerReseter =0;
        }
        else
        {
            CurrentlineBreakTimerReseter++;
        }
    }
    template <typename FishIndexType>
    void checkFishHealth(Hook& hook,GameState& gameState,FishIndexType& fishIndex,int levelIndex)
    {
        if(currentFishHealth <= 0)
        {   
            gameState.playing =0;
            gameState.caught =1;
        }
    }
    int checkIfFishGoingOutsideTheBox(int positionX,int positionY)
    {
        if(positionX > 0 && positionX < 640 && positionY > 0 && positionY < 480)
        {
            return 1;
        }
        return 0;
    }
    void reflex()
    {
        if(reflexActive ==1)
        {
            if(currentReflexTimer <= 0)
            {
                lineBreakCurrentTimer+=lineConsequence;
                resetReflex();
            }
            else
            {
                currentReflexTimer--;
            }
            
        }
        else
        {
            if(reflexChance <= 0)
            {
                reflexActive=1;
            }
            else
            {
                reflexChance--;
            }
        }

    }
    void resetReflex()
    {
        reflexChance = std::rand() % 1940 + 60;
        reflexSide = std::rand() % 2;
        currentReflexTimer = maxReflexTimer;
        reflexActive = 0;
    }
    template <typename FishIndexType>
    void reset(Hook& hook,FishIndexType& fishIndex,int levelIndex)
    {
        active =0;
        initialise(fishIndex,levelIndex);
        hook.reset();
    }
    template <typename FishIndexType>
    void resetOnlyFish(FishIndexType& fishIndex,int levelIndex)
    {
        active =0;
        initialise(fishIndex,levelIndex);
    }   
};

#endif // FISH_H
