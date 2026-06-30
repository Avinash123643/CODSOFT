#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <vector>

class TicTacToe {
private:
    std::vector<char> board;
    char currentPlayer;

    void printBoard() const;
    bool checkWin(char player) const;
    bool isFull() const;

public:
    TicTacToe();
    void playGame();
};

#endif