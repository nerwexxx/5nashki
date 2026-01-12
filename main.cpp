#include "game.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
    bool quit = false;

    setlocale(LC_ALL,"RUS");

    while (!quit) {
        cout << "\n=== Меню игры 'Пятнашки' ===\n";
        cout << "1. Новая игра\n";
        cout << "2. Загрузить игру\n";
        cout << "3. Выйти\n";
        cout << "Выберите пункт (1-3): ";

        string input;
        getline(cin, input);

        Board board;
        int emptyRow = 0, emptyCol = 0, moves = 0;
        bool gameLoaded = false;

        if (input == "1") {
            shuffleBoard(board, emptyRow, emptyCol);
            moves = 0;
            gameLoaded = true;
        } else if (input == "2") {
            if (loadGame("save.txt", board, emptyRow, emptyCol, moves)) {
                cout << "Игра загружена!\n";
                gameLoaded = true;
            } else {
                cout << "Файл сохранения не найден. Создаём новую игру.\n";
                shuffleBoard(board, emptyRow, emptyCol);
                moves = 0;
                gameLoaded = true;
            }
        } else if (input == "3") {
            quit = true;
            continue;
        } else {
            cout << "Неверный ввод. Введите 1, 2 или 3.\n";
            continue;
        }

        if (gameLoaded) {
            bool inGame = true;
            while (inGame) {
                printBoard(board);
                cout << "Ходов: " << moves << "\n";

                if (isSolved(board)) {
                    cout << "\n Поздравляем! Вы выиграли!\n";
                    break;
                }

                cout << "\nУправление:\n";
                cout << "W — вверх, A — влево, S — вниз, D — вправо\n";
                cout << "Q — сохранить и выйти в меню\n";
                cout << "Ваш ход: ";

                getline(cin, input);
                if (input.empty()) continue;

                char cmd = toupper(static_cast<unsigned char>(input[0]));

                if (cmd == 'Q') {
                    if (saveGame("save.txt", board, emptyRow, emptyCol, moves)) {
                        cout << "Игра сохранена.\n";
                    } else {
                        cout << "Не удалось сохранить игру.\n";
                    }
                    inGame = false;
                } else if (cmd == 'W' || cmd == 'A' || cmd == 'S' || cmd == 'D') {
                    if (makeMove(board, emptyRow, emptyCol, cmd)) {
                        moves++;
                    } else {
                        cout << "Недопустимый ход! Попробуйте другое направление.\n";
                    }
                } else {
                    cout << "Неизвестная команда. Используйте W, A, S, D или Q.\n";
                }
            }
        }
    }

    return 0;
}