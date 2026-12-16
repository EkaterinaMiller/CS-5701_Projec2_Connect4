/**
 * @file human_player.cpp
 * @author Ekaterina Miller
 * @brief Implementation of the Human_player class for Connect4 game, 
 *        allowing user input for moves
 * @date 2026-06-02
 * 
 */
#include "../include/gui_human_player.h"
#include "../include/helpers.h"
#include <chrono>
/**
 * @brief Makes a move for the human player
 * @param min minimum available move column index
 * @param max maximum available move column index
 */
bool GUI_Human_player::setSelectedColumn(int column){
    // auto start = std::chrono::steady_clock::now();
    if (!mConnectBoard.placeToken(mToken,column)){
        return false;
    }
    // auto end = std::chrono::steady_clock::now();
    // std::chrono::duration<double, std::milli> elapsed = end - start;
    // mMoveTimes.push_back(elapsed.count());
    return true;
}