#ifndef GAME_H
#define GAME_H
#include "gui_states.h"
// #include "gui_human_player.h"
#include "player.h"
#include "AI_player.h"
#include "gui_menu.h"
#include "gui_board.h"
#include "human_player.h"
#include <SFML/Graphics.hpp>
#include <iostream>
const sf::Color MESSAGE({203, 198, 245});
const int CHAR_SIZE {30};
class Game
{
public:
    Game(sf::Vector2f size);
    ~Game(){};

    void handleInput(sf::RenderWindow& mWindow);
    void update(double elapsedTime, sf::RenderWindow& mWindow);
    void render(sf::RenderWindow& mWindow);
    int getColumn(const sf::Event& e,sf::RenderWindow& mWindow);
    void reset();
    //bool isDone() const;
    
    private:
    void setTheGame(sf::Vector2f size);
    void endOfGameOutput(sf::RenderWindow& window);
    void advanceTurnOrFinish(sf::RenderWindow& window);
    Mode mGameMode=HvsH;
    State mGameState=START;
    Menu mMenu;
    Board mBoard;
    sf::Font mFont;
    sf::Text mModeMessage;
    sf::Text mTurnMessage;
    //Connect4 mGame;it is part of Board
    Player * mPlayer[2];
    int mTurn{0};
    // int mDepth{6};
    // bool mPruning{true};
    bool ai1{false};
    bool ai2{false};
    std::array<sf::RectangleShape, NUM_COL> mTargets;
   
};

#endif