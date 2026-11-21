#ifndef GAME_STATE_H
#define GAME_STATE_H

class GameState {
public:
    int playing;
    int pause;
    int hooked;
    int caught;

    void currentStateCaught()
    {
        caught =0;
        playing =1;
    }
    void currentStateHooked()
    {
        hooked =0;
        playing =1;
    }
};

#endif // GAME_STATE_H
