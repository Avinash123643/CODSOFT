#include "tictactoe.h"
#include <iostream>

TicTacToe::TicTacToe() : board(9, ' '), currentPlayer('X') {}

void TicTacToe::printBoard() const {
    std::cout << "\n";
    for (int i = 0; i < 9; i += 3) {
        std::cout << " " << board[i] << " | " << board[i+1] << " | " << board[i+2] << " \n";
        if (i < 6) std::cout << "---+---+---\n";
    }
    std::cout << "\n";
}

bool TicTacToe::checkWin(char player) const {
    const int wins[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (const auto& w : wins) {
        if (board[w[0]] == player && board[w[1]] == player && board[w[2]] == player)
            return true;
    }
    return false;
}

bool TicTacToe::isFull() const {
    for (char c : board) if (c == ' ') return false;
    return true;
}

void TicTacToe::playGame() {
    std::cout << "=== Tic-Tac-Toe Game ===\n";
    bool gameOver = false;

    while (!gameOver) {
        printBoard();
        int move;
        std::cout << "Player " << currentPlayer << ", enter position (1-9): ";
        std::cin >> move;
        move--;

        if (move < 0 || move > 8 || board[move] != ' ') {
            std::cout << "Invalid move!\n";
            continue;
        }

        board[move] = currentPlayer;

        if (checkWin(currentPlayer)) {
            printBoard();
            std::cout << "Player " << currentPlayer << " WINS! 🎉\n";
            gameOver = true;
        } else if (isFull()) {
            printBoard();
            std::cout << "It's a DRAW!\n";
            gameOver = true;
        } else {
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}