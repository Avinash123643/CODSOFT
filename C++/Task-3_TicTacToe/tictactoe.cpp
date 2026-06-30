#include "tictactoe.h"
#include <iostream>

TicTacToeGame::TicTacToeGame() : gameBoard(9, '-'), currentTurn('X'), totalMoves(0) {}

void TicTacToeGame::showBoard() const {
    std::cout << "\n   Tic-Tac-Toe Board\n";
    for (int i = 0; i < 9; i += 3) {
        std::cout << "   " << gameBoard[i] << " | " << gameBoard[i+1] << " | " << gameBoard[i+2] << "\n";
        if (i < 6) std::cout << "  ---+---+---\n";
    }
}

bool TicTacToeGame::hasWinner(char symbol) const {
    const int winningCombos[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (const auto& combo : winningCombos) {
        if (gameBoard[combo[0]] == symbol && gameBoard[combo[1]] == symbol && gameBoard[combo[2]] == symbol)
            return true;
    }
    return false;
}

bool TicTacToeGame::isBoardFull() const {
    return totalMoves == 9;
}

void TicTacToeGame::startNewGame() {
    std::cout << "=== Welcome to Tic-Tac-Toe ===\n";
    bool gameEnded = false;

    while (!gameEnded) {
        showBoard();
        int position;
        std::cout << "\nPlayer " << currentTurn << " - Enter position (1-9): ";
        std::cin >> position;
        position--;

        if (position < 0 || position > 8 || gameBoard[position] != '-') {
            std::cout << "Invalid move! Position already taken or out of range.\n";
            continue;
        }

        gameBoard[position] = currentTurn;
        totalMoves++;

        if (hasWinner(currentTurn)) {
            showBoard();
            std::cout << "\n🎉 Player " << currentTurn << " WINS!\n";
            gameEnded = true;
        } else if (isBoardFull()) {
            showBoard();
            std::cout << "\n🤝 Game is a DRAW!\n";
            gameEnded = true;
        } else {
            currentTurn = (currentTurn == 'X') ? 'O' : 'X';
        }
    }
}