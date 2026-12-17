#ifndef STATES_H
#define STATES_H
#include <iostream>
//SWITCH state is created to see whose turn is this. It is state between turns
enum State {NO_ACTION, START, SETUP, GAME, SWITCH, RESULT};
enum Mode{UKN, HvsH, HvsA, AvsH, AvsA};
const std::string MODE[]{"MODE: choose one", "MODE: Human vs Human", "MODE: Human vs AI", "MODE: AI vs Human", "MODE: AI vs AI"};
// const std::string TURN[]{"GREEN player turn", "BLUE player turn"};

#endif