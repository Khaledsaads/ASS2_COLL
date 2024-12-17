#ifndef ULTIMATE_BOARD_H
#define ULTIMATE_BOARD_H
#include "3x3X_O.h"
#include <vector>
#include <iostream>
using namespace std;
template <typename T>
class UltimateBoard : public Board<T> {
private:
    X_O_Board<T> small_boards[3][3]; // 3x3 grid of smaller boards
    char main_board_winner[3][3];             // Track small board winners
    int total_boards_won;
public:
    UltimateBoard();
    bool update_board(int row, int col, T symbol) override; // Unified input (0-8)
    void display_board() override;
    bool is_win() override;
    bool is_draw() override;
    bool game_is_over() override;
    void mark_small_board_as_won(int bx, int by, T symbol); // Update small board cells when won
};

template <typename T>
class UltimatePlayer : public Player<T> {
public:
    UltimatePlayer(string name, T symbol);
    void getmove(int& row, int& col) override; // Direct row and column input
};

template <typename T>
class UltimateRandomPlayer : public RandomPlayer<T> {
public:
    UltimateRandomPlayer(T symbol);
    void getmove(int& row, int& col) override; // Direct random row and column generation
};

// Implementation
#include "Ultimate.h"
#include <iomanip>

template <typename T>
UltimateBoard<T>::UltimateBoard() {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            main_board_winner[i][j] = ' ';
    total_boards_won = 0;
}

// Mark all cells in a small board with the winner's symbol
template <typename T>
void UltimateBoard<T>::mark_small_board_as_won(int bx, int by, T symbol) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            small_boards[bx][by].board[i][j] = symbol; // Set all cells to the winner's symbol
        }
    }
}

// Update board based on unified row, col input
template <typename T>
bool UltimateBoard<T>::update_board(int row, int col, T symbol) {
    if (row < 0 || row >= 9 || col < 0 || col >= 9) return false; // Invalid input
    // Determine the small board and cell within it
    int bx = row / 3; // Small board row
    int by = col / 3; // Small board column
    int x = row % 3;  // Cell row within small board
    int y = col % 3;  // Cell column within small board

    // Update the corresponding small board
    if (small_boards[bx][by].board[x][y] == 0) { // Ensure cell is empty
        small_boards[bx][by].board[x][y] = symbol; // Place symbol in the cell

        // Check for a win in the small board
        if (small_boards[bx][by].is_win()) {
            main_board_winner[bx][by] = symbol;
            total_boards_won++;
            mark_small_board_as_won(bx, by, symbol); // Mark all cells in this small board
        }
        return true;
    }
    return false; // Cell already occupied
}

// Display the full 9x9 board
template <typename T>
void UltimateBoard<T>::display_board() {
    cout << "\nMain Ultimate Tic-Tac-Toe Board:\n";
    for (int big_row = 0; big_row < 3; ++big_row) {
        for (int row = 0; row < 3; ++row) {
            for (int big_col = 0; big_col < 3; ++big_col) {
                for (int col = 0; col < 3; ++col) {
                    char cell = small_boards[big_row][big_col].board[row][col];
                    cout << (cell ? cell : '-') << " ";
                }
                cout << "| "; // Divider between small boards
            }
            cout << "\n";
        }
        cout << "-----------------------\n"; // Divider between rows of small boards
    }
}

// Check for a win in the main board
template <typename T>
bool UltimateBoard<T>::is_win() {
    for (int i = 0; i < 3; i++) {
        if ((main_board_winner[i][0] == main_board_winner[i][1] &&
            main_board_winner[i][1] == main_board_winner[i][2] &&
            main_board_winner[i][0] != ' ') ||
            (main_board_winner[0][i] == main_board_winner[1][i] &&
                main_board_winner[1][i] == main_board_winner[2][i] &&
                main_board_winner[0][i] != ' '))
            return true;
    }
    if ((main_board_winner[0][0] == main_board_winner[1][1] &&
        main_board_winner[1][1] == main_board_winner[2][2] &&
        main_board_winner[0][0] != ' ') ||
        (main_board_winner[0][2] == main_board_winner[1][1] &&
            main_board_winner[1][1] == main_board_winner[2][0] &&
            main_board_winner[0][2] != ' '))
        return true;
    return false;
}

// Check for a draw in the game
template <typename T>
bool UltimateBoard<T>::is_draw() {
    return total_boards_won == 9 && !is_win();
}

// Check if the game is over
template <typename T>
bool UltimateBoard<T>::game_is_over() {
    return is_win() || is_draw();
}







template <typename T>
UltimatePlayer<T>::UltimatePlayer(string name, T symbol) : Player<T>(name, symbol) {}

template <typename T>
void UltimatePlayer<T>::getmove(int& row, int& col) {
    cout << this->name << " (" << this->symbol << "), enter your move (row and column 0-8): ";
    cin >> row >> col;
    while (row < 0 || row >= 9 || col < 0 || col >= 9) {
        cout << "Invalid input. Enter row (0-8) and column (0-8): ";
        cin >> row >> col;
    }
}

template <typename T>
UltimateRandomPlayer<T>::UltimateRandomPlayer(T symbol) : RandomPlayer<T>(symbol) {
    srand(static_cast<unsigned int>(time(0))); // Seed the random number generator
}

template <typename T>
void UltimateRandomPlayer<T>::getmove(int& row, int& col) {
    row = rand() % 9; // Random row (0-8)
    col = rand() % 9; // Random column (0-8)
    cout << this->name << " (" << this->symbol << ") chooses row " << row << " and column " << col << ".\n";
}

#endif // ULTIMATE_BOARD_H