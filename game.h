#pragma once
#include <array>
#include <string>

// Игровое поле: 4x4
using Board = std::array<std::array<int, 4>, 4>;

// Выводит игровое поле в консоль
void printBoard(const Board& board);

// Генерирует решаемую начальную позицию, перемешивая выигрышную конфигурацию
void shuffleBoard(Board& board, int& emptyRow, int& emptyCol);

// Выполняет ход (W/A/S/D). Возвращает true при успехе.
bool makeMove(Board& board, int& emptyRow, int& emptyCol, char direction);

// Проверяет, собрана ли головоломка
bool isSolved(const Board& board);

// Сохраняет игру в текстовый файл
bool saveGame(const std::string& filename, const Board& board, int emptyRow, int emptyCol, int moves);

// Загружает игру из текстового файла
bool loadGame(const std::string& filename, Board& board, int& emptyRow, int& emptyCol, int& moves);