#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>

class TicTacToeGame {
private:
    std::vector<char> gameBoard;
    char currentTurn;
    int totalMoves;

    void showBoard() const;
    bool hasWinner(char symbol) const;
    bool isBoardFull() const;
    std::string getWinnerMessage() const;

public:
    TicTacToeGame();
    void startNewGame();
};

#endif