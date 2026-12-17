#include "../include/gui_game.h"

Game::Game(sf::Vector2f size):mModeMessage(mFont), mTurnMessage(mFont)
{
    mGameState = START;
    if (!mFont.openFromFile("assets/college.ttf"))
    {
        std::cerr<<"Error opening file\n";
        exit(2);
    }
    mMenu.setSize({size.x*7/20, size.y});
    mBoard.setPosition({size.x*7/20, 0});
    mBoard.setSize({size.x*13/20, size.y});
    mModeMessage.setFont(mFont);
    mModeMessage.setCharacterSize(CHAR_SIZE);
    mTurnMessage.setFont(mFont);
    mTurnMessage.setCharacterSize(CHAR_SIZE);
    mModeMessage.setFillColor(MESSAGE);
    mTurnMessage.setFillColor(MESSAGE);
    mModeMessage.setString("");
    mTurnMessage.setString("");
    mTurnMessage.setPosition({size.x*0.4f, 100}); 
    float diskRadius = mBoard.getSize().x*0.05;
    sf::Vector2f startPosition = mBoard.getPosition()+sf::Vector2f({diskRadius*1.2f, -mBoard.getSize().y/7.f});
    float targetWidth = diskRadius*2.2;
    for (int i{0}; i<NUM_COL; i++){

        mTargets[i].setSize({targetWidth, mBoard.getSize().y});
        mTargets[i].setPosition(startPosition+sf::Vector2f({targetWidth*i*1.17f, 0}));
        mTargets[i].setOutlineColor(sf::Color::Black);
        mTargets[i].setOutlineThickness(2);
    }
}
/**
 * spine untill mose click inside target
 * return column
 */
int Game::getColumn(const sf::Event& e,sf::RenderWindow& window)
{
    const auto* click = e.getIf<sf::Event::MouseButtonPressed>();
    if (!click || click->button != sf::Mouse::Button::Left)
        return -1;

    const sf::Vector2f position = window.mapPixelToCoords(click->position);
    for (int i = 0; i < NUM_COL; ++i) {
        if (mTargets[i].getGlobalBounds().contains(position))
            return i;
    }
    return -1;
}
//Handle events from input devices and the window
void Game::handleInput(sf::RenderWindow& window)
{
    sf::Vector2f size =static_cast<sf::Vector2f>(window.getSize());
    while(const std::optional<sf::Event> event =window.pollEvent())
    {
        if(event->is<sf::Event::Closed>())
        {
            // Close window button clicked.
            window.close();
        }
        switch (mGameState)
        {
        case START:
            if (mMenu.handleInput(*event, window) == SETUP) {
                mGameState = SETUP;
            }
            break;
        case SETUP:
            setTheGame(size); //mGameState=SWITCH;
            break;
        case SWITCH:
            //do nothing, dispalay whose turn is next
            break;
        case GAME:
            // mBoard.handleInput(*event, window);
            if (auto* human = dynamic_cast<Human_player*>(mPlayer[mTurn])) {
                // The current player is human.
                int column = getColumn(*event, window);
                if (column != -1 && human->setSelectedColumn(column)) {
                    advanceTurnOrFinish(window);
//                    mGameState = SWITCH;
                }
            }
            break;
        case RESULT:
//std::cout<<"Game::handleInput case result" <<std::endl;
            //user press restart
            if (mMenu.handleInput(*event, window)==START){
std::cout<<"reseting the board" <<std::endl;
                reset();
            }
            break;
        default:
            break;
        }
    }
}

//Update objects in the scene
void Game::update(double elapsedTime, sf::RenderWindow& window)
{
    switch (mGameState)
    {
    case START:
        mMenu.update(window);
        mBoard.update(elapsedTime, window);
        break;
    case SETUP:
        mMenu.update(window);
        mBoard.update(elapsedTime, window);
        break;
    case SWITCH:
        mBoard.update(elapsedTime, window);
        mTurnMessage.setFillColor(OPONENT_COLOR[mTurn]);
        mTurnMessage.setString(OPONENTS_COLOR_STRING[mTurn]+" player turn");
        mGameState = GAME;
        break;
    case GAME:
        // mTurnMessage.setFillColor(OPONENT_COLOR[mTurn]);
        // mTurnMessage.setString(OPONENTS_COLOR_STRING[mTurn]+" player turn");
        //If AI is one of the playes, update AI
        if (dynamic_cast<AI_player*>(mPlayer[mTurn])) {
            mPlayer[mTurn]->makeaMove(0, NUM_COL-1);
            advanceTurnOrFinish(window);
        }
        mBoard.update(elapsedTime, window);
        break;
    case RESULT:
        mMenu.update(window);
        mBoard.update(elapsedTime, window);
        break;
    default://NO_ACTION -do nothing
        mMenu.update(window);
        mBoard.update(elapsedTime, window);
        //window.close();
        break;            
    }
}
void Game::endOfGameOutput(sf::RenderWindow& window)
{
    if (mBoard.isWin('X')){
            mTurnMessage.setString(OPONENTS_COLOR_STRING[0]+" oponent won!");
            mTurnMessage.setFillColor(OPONENT_COLOR[0]);
        }else if (mBoard.isWin('O')){
            mTurnMessage.setString(OPONENTS_COLOR_STRING[1]+" oponent won!");
            mTurnMessage.setFillColor(OPONENT_COLOR[1]);
        }else{
            mTurnMessage.setString("It is tie...");
            mTurnMessage.setFillColor(MESSAGE);
        }
        mTurnMessage.setCharacterSize(CHAR_SIZE*2.f);
        mTurnMessage.setOrigin({mTurnMessage.getGlobalBounds().size.x/2, mTurnMessage.getGlobalBounds().size.y/2});
        sf::Vector2f size =static_cast<sf::Vector2f>(window.getSize());
        mTurnMessage.setPosition({size.x*27/40, 100});
}

void Game::advanceTurnOrFinish(sf::RenderWindow& window)
{
    if (mBoard.isWin('X') || mBoard.isWin('O') || mBoard.isFull()) {
        endOfGameOutput(window);
        mGameState = RESULT;
    } else {
        mTurn = (mTurn+1)%2;
        mGameState = SWITCH;
    }
}


//Render objects from the scene onto the window
void Game::render(sf::RenderWindow& window)
{
    window.clear(sf::Color::Black);
    mMenu.render(window);
    for (int i{0}; i<NUM_COL; i++){
        window.draw(mTargets[i]);
    }
    mBoard.render(window);
    window.draw(mModeMessage);
    window.draw(mTurnMessage);
    window.display();
}

void Game::setTheGame(sf::Vector2f size)
{     
    mTurn = 0;
    mGameMode=mMenu.getMode();
    switch (mGameMode)
    {    
    case HvsH:
        mPlayer[0] = new Human_player(mBoard, 'X');
        mPlayer[1] = new Human_player(mBoard, 'O');
        break;
    case HvsA:
        //getParameters(depth, pruning);
        mPlayer[0] = new Human_player(mBoard, 'X');
        mPlayer[1] = new AI_player(mBoard, 'O', 'X', mMenu.getDepth(), mMenu.getPruning());
        ai2 = true;
        break;
    case AvsH:
        //getParameters(depth, pruning);
        mPlayer[0] = new AI_player(mBoard, 'X', 'O', mMenu.getDepth(), mMenu.getPruning());
        mPlayer[1] = new Human_player(mBoard, 'O');
        ai1 = true;
        break;
    case AvsA:
        //getParameters(depth, pruning);
        mPlayer[0] = new AI_player(mBoard, 'X', 'O', mMenu.getDepth(), mMenu.getPruning());
        mPlayer[1] = new AI_player(mBoard, 'O', 'X', mMenu.getDepth(), mMenu.getPruning());
        ai1 = true;
        ai2 = true;
        break;
    case UKN:
        mGameState=START;
        return;
        break;
    }
    
    mModeMessage.setString(MODE[mGameMode]);
    mModeMessage.setOrigin({mModeMessage.getGlobalBounds().size.x/2, mModeMessage.getGlobalBounds().size.y/2});
    mModeMessage.setPosition({size.x*27/40, 50});
    mGameState = SWITCH;
}

void Game::reset()
{
    mBoard.reset();
    mGameMode=HvsH;
    mGameState=START;
    mModeMessage.setString("");
    mTurnMessage.setString("");
    mTurnMessage.setCharacterSize(CHAR_SIZE);
    mTurn = 0;
    ai1 = false;
    ai2 = false;
}