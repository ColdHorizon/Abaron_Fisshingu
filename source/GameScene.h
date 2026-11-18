#ifndef GAME_SCENE_H
#define GAME_SCENE_H

class GameScene {
public:
    int topOfWater;
    int underWater;
    int timer =0;

    void changeScene()
    {
        if(timer >= 120)
        {
            if(topOfWater ==1)
            {
                topOfWater =0;
                underWater =1;
                timer =0;
                return;
            }
            else
            {
                topOfWater =1;
                underWater =0;
                timer =0;
                return;
            }
        }
        timer++;
    }
};  

#endif // GAME_SCENE_H
