#include "game.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

void printBoard(const Board& board) {
    cout << "\n";
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == 0) {
                cout << "    ";
            } else if (board[i][j] < 10) {
                cout << " " << board[i][j] << "  ";
            } else {
                cout << " " << board[i][j] << " ";
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

void shuffleBoard(Board& board, int& emptyRow, int& emptyCol) {
    int num = 1;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            board[i][j] = (i == 3 && j == 3) ? 0 : num++;
        }
    }
    emptyRow = 3;
    emptyCol = 3;

    srand(static_cast<unsigned>(time(nullptr)));
    for (int step = 0; step < 300; step++) {
        int dir = rand() % 4;
        int newRow = emptyRow, newCol = emptyCol;
        if (dir == 0 && emptyRow > 0) newRow--;
        else if (dir == 1 && emptyRow < 3) newRow++;
        else if (dir == 2 && emptyCol > 0) newCol--;
        else if (dir == 3 && emptyCol < 3) newCol++;
        else continue;

        board[emptyRow][emptyCol] = board[newRow][newCol];
        board[newRow][newCol] = 0;
        emptyRow = newRow;
        emptyCol = newCol;
    }
}

bool makeMove(Board& board, int& emptyRow, int& emptyCol, char direction) {
    int newRow = emptyRow, newCol = emptyCol;
    if (direction == 'W' && emptyRow > 0) newRow--;
    else if (direction == 'S' && emptyRow < 3) newRow++;
    else if (direction == 'A' && emptyCol > 0) newCol--;
    else if (direction == 'D' && emptyCol < 3) newCol++;
    else return false;

    board[emptyRow][emptyCol] = board[newRow][newCol];
    board[newRow][newCol] = 0;
    emptyRow = newRow;
    emptyCol = newCol;
    return true;
}

bool isSolved(const Board& board) {
    int expected = 1;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (i == 3 && j == 3) return board[i][j] == 0;
            if (board[i][j] != expected++) return false;
        }
    }
    return true;
}

bool saveGame(const string& filename, const Board& board, int emptyRow, int emptyCol, int moves) {
    ofstream file(filename);
    if (!file.is_open()) return false;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            file << board[i][j] << " ";
        }
        file << "\n";
    }
    file << emptyRow << " " << emptyCol << "\n";
    file << moves << "\n";
    file.close();
    return true;
}

bool loadGame(const string& filename, Board& board, int& emptyRow, int& emptyCol, int& moves) {
    ifstream file(filename);
    if (!file.is_open()) return false;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (!(file >> board[i][j])) {
                file.close();
                return false;
            }
        }
    }
    if (!(file >> emptyRow >> emptyCol >> moves)) {
        file.close();
        return false;
    }
    file.close();
    return true;
}