#include "../include/gui_board.h"
Board::Board()
{
    mBackGround.setFillColor(BACKGROUND);
    mBackGround.setPosition(mGameAreaPosition);
    mBackGround.setSize(mGameAreaSize);
    if (!mBoardTexture.loadFromFile("assets/connect4_nobg.png"))
    {
        std::cerr<<"Error opening file\n";
        exit(1);
    }
    //create sprite that look like a button
    mBoardImag.setTexture(&mBoardTexture);
    float boardWidth = mGameAreaSize.x*11.f/13.f;
    float boardHight =  boardWidth*mBoardTexture.getSize().y/mBoardTexture.getSize().x;
    mBoardImag.setSize({boardWidth, boardHight});
    mBoardImag.setPosition({mGameAreaPosition.x+mGameAreaSize.x*1/13, 200});
    //prepare disks
    float diskRadius = mBoardImag.getGlobalBounds().size.x*0.05;
    for (int row{0}; row<NUM_ROW; row++){
        for (int col{0}; col<NUM_COL; col++)
        {
            mDiscs[row][col].setRadius(diskRadius+3);
            sf::Vector2f diskSize=mDiscs[row][col].getGlobalBounds().size;
            mDiscs[row][col].setOrigin({diskSize.x/2.f, diskSize.y/2.f});
            sf::Vector2f startPosition = mBoardImag.getPosition()+sf::Vector2f({diskRadius*2.28f, diskRadius*2.2f});
            float xOffset = mBoardImag.getGlobalBounds().size.x*0.129;
            float yOffset = mBoardImag.getGlobalBounds().size.y*0.149;
            mDiscs[row][col].setPosition(startPosition+sf::Vector2f({col*xOffset, row*yOffset}));
            //{436, 232}
            mDiscs[row][col].setFillColor(BACKGROUND);
        }
    }
}
void Board::setPosition(sf::Vector2f position)
{
    mGameAreaPosition = position;
    mBackGround.setPosition(mGameAreaPosition);
    mBoardImag.setPosition({mGameAreaPosition.x+mGameAreaSize.x*1/13, 200});
}
void Board::setSize(sf::Vector2f size)
{
    mGameAreaSize=size;
    mBackGround.setSize(mGameAreaSize);
    float boardWidth = mGameAreaSize.x*11.f/13.f;
    float boardHight =  boardWidth*mBoardTexture.getSize().y/mBoardTexture.getSize().x;
    mBoardImag.setSize({boardWidth, boardHight});
    mBoardImag.setPosition({mGameAreaPosition.x+mGameAreaSize.x*1/13, 200});
}
sf::Vector2f Board::getPosition() const
{
    return mBoardImag.getPosition();
}
sf::Vector2f Board::getSize() const
{
    return mBoardImag.getSize();
}
// void Board::handleInput(const sf::Event& e, sf::RenderWindow& window)
// {

// }
void Board::update(double elapsedTime, sf::RenderWindow& window)
{
    for (int row{0}; row<NUM_ROW; row++){
        for (int col{0}; col<NUM_COL; col++)
        {
            if (mBoard[row][col]=='X')
                mDiscs[row][col].setFillColor(OPONENT_COLOR[0]);
            else if (mBoard[row][col]=='O')
                mDiscs[row][col].setFillColor(OPONENT_COLOR[1]);
            else
                mDiscs[row][col].setFillColor(BACKGROUND);
        }
    }
}
void Board::render(sf::RenderWindow& window)
{
    window.draw(mBackGround);
    for (int row{0}; row<NUM_ROW; row++){
        for (int col{0}; col<NUM_COL; col++)
        {
            window.draw(mDiscs[row][col]);
        }
    }
    window.draw(mBoardImag);
}