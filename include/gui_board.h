#ifndef BOARD_H
#define BOARD_H
#include "gui_button.h"
#include "connect4.h"
const sf::Color BACKGROUND{243, 242, 250};
const sf::Color OPONENT_COLOR[2] {sf::Color::Green, sf::Color::Blue};
const std::string OPONENTS_COLOR_STRING[2] {"GREEN", "BLUE"};
// const sf::Color OPONENT1{sf::Color::Green};
// const sf::Color OPONENT2{sf::Color::Red};
class Board : public Connect4
{
public:
    Board();
    ~Board(){};

    // void handleInput(const sf::Event& e, sf::RenderWindow& window);
    void update(double elapsedTime, sf::RenderWindow& window);
    void render(sf::RenderWindow& window);
    void setPosition(sf::Vector2f position);
    void setSize(sf::Vector2f size);
    sf::Vector2f getSize() const;
    sf::Vector2f getPosition() const;


private:
    sf::Vector2f mGameAreaPosition{350, 0};
    sf::Vector2f mGameAreaSize{650, 800};
    sf::Texture mBoardTexture;
    sf::RectangleShape mBackGround;
    sf::RectangleShape mBoardImag;  
    std::array<std::array<sf::CircleShape, NUM_COL>, NUM_ROW> mDiscs;
};
#endif