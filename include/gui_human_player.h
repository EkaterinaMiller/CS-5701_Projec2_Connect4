/**
 * @file gui_human_player.h
 * @author Ekaterina Miller
 * @brief Human player class for Connect4 game, allowing user input for moves
 * @date 2026-06-02
 * 
 */
#ifndef GUI_HUMAN_PLAYER_H
#define GUI_HUMAN_PLAYER_H
#include "connect4.h"
#include "player.h" 
#include <array>
#include <SFML/Graphics.hpp>

class GUI_Human_player: public Player
{
public:
    // GUI_Human_player(Connect4 & board, char token, std::array<sf::RectangleShape, NUM_COL> &targets) : Player(board, token), mTargets(targets) {}
    GUI_Human_player(Connect4 & board, char token) : Player(board, token) {}
    virtual void makeaMove(int min, int max) override{};//I can't use it
    bool setSelectedColumn(int column); 
    virtual ~GUI_Human_player() = default;
// private:
//     std::array<sf::RectangleShape, NUM_COL>& mTargets;

};
#endif 