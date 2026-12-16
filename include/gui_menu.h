#ifndef MENU_H
#define MENU_H

#include "gui_button.h"
#include "gui_states.h"

const sf::Color TEXT_COLOR({51, 37, 153});
class Menu
{
public:
    Menu();
    ~Menu(){};

    State handleInput(const sf::Event& e, sf::RenderWindow& window);
    void update(sf::RenderWindow& window);
    void render(sf::RenderWindow& window);
    void setSize(sf::Vector2f size);
    void setPosition(sf::Vector2f position);
    bool getPruning() const {return mPruning;}
    int getDepth() const {return mDepth;}
    Mode getMode(){return mMode;}


private:
    Mode mMode = UKN;
    sf::Vector2f mPosition{0,0};
    sf::Vector2f mMenuSize{200, 500};
    sf::RectangleShape mMenu;
    sf::Font mFont;
    sf::Text mTitle;
    sf::Text mInstruction;
    Button mHumanVsHuman;
    Button mHumanVsAi;
    Button mAiVsHuman;
    Button mAiVsAi;
    //depth of min/max algorithe
    Button mMinusButton;
    Button mPlusButton;
    sf::Text mDepthText;
    int mDepth{6};
    //pruning
    Button mSlowButton;
    Button mFastButton;
    bool mPruning{false};

    Button mStartButton;
    Button mRestartButton;
    sf::Text mResult;
};
#endif