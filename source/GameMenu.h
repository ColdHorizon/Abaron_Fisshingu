#ifndef GAME_MENU_H
#define GAME_MENU_H

class GameMenu {
public:
    int firstTime =1;
    int inGame =0;
    int inGameValueSystem =0;
    int inGameCleaner =0;
    int startMenu =1;
    int startMenuValueSystem =1;
    int startMenuCleaner =1;
    void startGame()
    {
        startMenu =0;
        inGame =1;
        inGameValueSystem =1;
        inGameCleaner =1;
    }
    void quitGame()
    {
        startMenu =1;
        inGame =0;
        startMenuValueSystem =1;
        startMenuCleaner =1;
    }

};

#endif // GAME_MENU_H
