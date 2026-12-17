#include "../include/gui_menu.h"
#include <string>
Menu::Menu():mTitle(mFont), mInstruction(mFont), mDepthText(mFont), mResult(mFont)
{
    const sf::Vector2f BUTTON_SIZE{mMenuSize.x*5/7, 50};
    mMode = UKN;
    // mMenu.setPosition(mPosition);
    mMenu.setFillColor(sf::Color({203, 198, 245}));
    // mMenu.setSize(mMenuSize);

    if (!mFont.openFromFile("assets/college.ttf"))
    {
        std::cerr<<"Error opening file\n";
        exit(2);
    }
    mTitle.setFont(mFont);
    mTitle.setCharacterSize(mMenuSize.x/7);
    mTitle.setString("Connect 4");
    mTitle.setFillColor(TEXT_COLOR);

    mInstruction.setFont(mFont);
    mInstruction.setString("Choose the mode below");
    mInstruction.setFillColor(TEXT_COLOR);
    // mInstruction.setCharacterSize(mMenuSize.x/15);

    mHumanVsHuman.setText("Human vs Human");
    mHumanVsHuman.setColor(sf::Color::Blue);

    mHumanVsAi.setText("Human vs AI");
    mHumanVsAi.setColor(sf::Color::Blue);

    mAiVsHuman.setText("AI vs Human");
    mAiVsHuman.setColor(sf::Color::Blue);

    mAiVsAi.setText("Ai vs Ai");
    mAiVsAi.setColor(sf::Color::Blue); //sf::Color({42, 16, 232}));

    mMinusButton.setText("-");
    mMinusButton.setColor(sf::Color::Blue);
    mDepthText.setFont(mFont);
    mDepthText.setFillColor(TEXT_COLOR);
    mDepthText.setString(std::to_string(mDepth));
    mPlusButton.setText("+");
    mPlusButton.setColor(sf::Color::Blue);
    mSlowButton.setText("Slow");
    mSlowButton.setColor(sf::Color::Blue);
    mFastButton.setText("Fast");
    mFastButton.setColor(sf::Color::Blue);


    mStartButton.setText("Start");
    mStartButton.setColor(sf::Color::Blue);


    mRestartButton.setText("Restart");
    mRestartButton.setColor(sf::Color::Blue);


    mResult.setFont(mFont);
    mResult.setString(MODE[mMode]);
    mResult.setFillColor(sf::Color({51, 37, 153}));

    setSize(mMenuSize);//it woll call set position

}
void Menu::setSize(sf::Vector2f size)
{
    mMenuSize=size;
    const sf::Vector2f BUTTON_SIZE{mMenuSize.x*5/7, 50};

    mMenu.setSize(mMenuSize);

    mTitle.setCharacterSize(mMenuSize.x/7);
    mTitle.setOrigin({mTitle.getGlobalBounds().size.x/2, mTitle.getGlobalBounds().size.y/2});
    // mTitle.setPosition({mPosition.x + mMenuSize.x/2, mPosition.y + 30});

    mInstruction.setCharacterSize(mMenuSize.x/15);
    mInstruction.setOrigin({mInstruction.getGlobalBounds().size.x/2, mInstruction.getGlobalBounds().size.y/2});
    // mInstruction.setPosition({mPosition.x + mMenuSize.x/2, mPosition.y + 80});

    // mHumanVsHuman.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 180});
    mHumanVsHuman.setSize(BUTTON_SIZE);
    // mHumanVsAi.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 250});
    mHumanVsAi.setSize(BUTTON_SIZE);
    // mAiVsHuman.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 320});
    mAiVsHuman.setSize(BUTTON_SIZE);
    // mAiVsAi.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 390});
    mAiVsAi.setSize(BUTTON_SIZE);

    mMinusButton.setSize({BUTTON_SIZE.x/6, BUTTON_SIZE.y});
    mDepthText.setCharacterSize(mMenuSize.x/15);
    mDepthText.setOrigin({mDepthText.getGlobalBounds().size.x/2, mDepthText.getGlobalBounds().size.y/2});
    mPlusButton.setSize({BUTTON_SIZE.x/6, BUTTON_SIZE.y});

    mSlowButton.setSize({BUTTON_SIZE.x/2, BUTTON_SIZE.y});
    // mSlowButton.setPosition({mPosition.x+ mMenuSize.x/4.f, mPosition.y + 590});
    mFastButton.setSize({BUTTON_SIZE.x/2, BUTTON_SIZE.y});
    // mFastButton.setPosition({mPosition.x+ mMenuSize.x/4.f, mPosition.y + 590});
    
    mStartButton.setSize({mMenuSize.x/4, 50});
    // mStartButton.setPosition({mPosition.x+ mMenuSize.y/4.f, mPosition.y + mMenuSize.y-100});
    
    mRestartButton.setSize({mMenuSize.x/4, 50});
    // mRestartButton.setPosition({mPosition.x+ mMenuSize.y*3/4.0f, mPosition.y + mMenuSize.y-100});
    
    mResult.setCharacterSize(mMenuSize.x/15);
    // mResult.setPosition({mPosition.x + 15, mPosition.y + 720});
    setPosition(mPosition);
}
void Menu::setPosition(sf::Vector2f position)
{
    mPosition = position;
    mMenu.setPosition(mPosition);

    //mTitle.setPosition({mPosition.x + mMenuSize.x/2, mPosition.y +mMenuSize.y/2});
    mTitle.setPosition({mPosition.x + mMenuSize.x/2, mPosition.y + 30});

    //mInstruction.setPosition({mPosition.x + mMenuSize.x/2, mPosition.y + 50});
    mInstruction.setPosition({mPosition.x + mMenuSize.x/2, mPosition.y + 80});

    mHumanVsHuman.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 180});

    mHumanVsAi.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 250});

    mAiVsHuman.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 320});

    mAiVsAi.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 390});

    mMinusButton.setPosition({mPosition.x+ mMenuSize.x/5, mPosition.y + 490});
    mDepthText.setPosition({mPosition.x+ mMenuSize.x/2, mPosition.y + 490});
    mPlusButton.setPosition({mPosition.x+ mMenuSize.x*4/5, mPosition.y + 490});

    mSlowButton.setPosition({mPosition.x+ mMenuSize.x/3.f, mPosition.y + 590});

    mFastButton.setPosition({mPosition.x+ mMenuSize.x*2/3.f, mPosition.y + 590});
    
    mStartButton.setPosition({mPosition.x+ mMenuSize.x/4.f, mPosition.y + 690});
    
    mRestartButton.setPosition({mPosition.x+ mMenuSize.x*3/4.f, mPosition.y + 690});
    
    mResult.setPosition({mPosition.x + 15, mPosition.y + 720});
}

State Menu::handleInput(const sf::Event& e, sf::RenderWindow& window)
{
    if (mHumanVsHuman.handleInput(e, window)){
        mMode = HvsH;
    }
    if(mHumanVsAi.handleInput(e, window)){
        mMode = HvsA;
    }
    if(mAiVsHuman.handleInput(e, window)){
        mMode = AvsH;
    }
    if(mAiVsAi.handleInput(e, window)){
        mMode = AvsA;
    }
    if(mMinusButton.handleInput(e, window)){
        if (mDepth > 0){
            mDepth--;
            mDepthText.setString(std::to_string(mDepth));
        }
    }
    if(mPlusButton.handleInput(e, window)){
        if (mDepth < 15){
            mDepth++;
            mDepthText.setString(std::to_string(mDepth));
        }
    }
    if(mSlowButton.handleInput(e, window)){
        mPruning=false;
    }
    if(mFastButton.handleInput(e, window)){
        mPruning=true;
    }
    if(mStartButton.handleInput(e, window)){
        return SETUP;
    }
    if(mRestartButton.handleInput(e, window)){
        return START;
    }
    return NO_ACTION;
}

void Menu::update(sf::RenderWindow& window)
{
    mHumanVsHuman.update();
    mHumanVsAi.update();
    mAiVsHuman.update();
    mAiVsAi.update();
    mMinusButton.update();
    mPlusButton.update();
    mSlowButton.update();
    mFastButton.update();
    mStartButton.update();
    mRestartButton.update();
    std::string result = MODE[mMode];
    if (mMode == HvsA || mMode == AvsH || mMode == AvsA){
        result += ("\nDepth: "+std::to_string(mDepth));
        if (mPruning){
            result+=" with pruning";
        }else{
            result+=" without pruning";
        }
    }
    mResult.setString(result);
}
void Menu::render(sf::RenderWindow& window)
{
    window.draw(mMenu);
    window.draw(mTitle);
    window.draw(mInstruction);
    window.draw(mHumanVsHuman);
    window.draw(mHumanVsAi);
    window.draw(mAiVsHuman);
    window.draw(mAiVsAi);
    window.draw(mMinusButton);
    window.draw(mDepthText);
    window.draw(mPlusButton);
    window.draw(mSlowButton);
    window.draw(mFastButton);
    window.draw(mStartButton);
    window.draw(mRestartButton);
    window.draw(mResult);

}
