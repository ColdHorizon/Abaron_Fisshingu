#ifndef GAME_SCENE_H
#define GAME_SCENE_H
#include "MusicManager.h"
class GameScene {
public:
    int topOfWater;
    int underWater;
    int caughtFish;
    int timer =0;

    void changeSceneWater(MusicManager& musicManager)
    {
        if(timer >= 120)
        {
            if(topOfWater ==1)
            {
                musicManager.changeMusic =1;
                caughtFish =0;
                topOfWater =0;
                underWater =1;
                timer =0;
                return;
            }
            else
            {
                musicManager.changeMusic =1;
                caughtFish =0;
                topOfWater =1;
                underWater =0;
                timer =0;
                return;
            }
        }
        timer++;
    }
    void changeSceneCaught(MusicManager& musicManager)
    {
        if(timer >= 120)
        {
            if(caughtFish ==1)
            {
                musicManager.changeMusic =1;
                underWater =0;
                caughtFish =0;
                topOfWater =1;
                timer =0;
                return;
            }
            else
            {
                underWater =0;
                caughtFish =1;
                topOfWater =0;
                timer =0;
                return;
            }
        }
        timer++;
    }
};

#endif // GAME_SCENE_H
