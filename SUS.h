//
// Created by user on 12/14/2024.
//

#ifndef SUS_H
#define SUS_H
#include"BoardGame_Classes.h"
#include <bits/stdc++.h>
inline  int player1 = 0;
inline int player2 = 0;
inline int cnts = 0;
template<typename T>
class SUS_Board :public Board<T>{
public:
    SUS_Board();
    bool update_board(int x, int y, T symbol);
    void display_board();
    bool is_win();
    bool is_draw();
    bool game_is_over();
};
template<typename  T>
class SUS_Player:public  Player<T>{
public:
    SUS_Player(string name, T symbol);
    void getmove(int& x, int& y);
};
template<typename T>
class SUS_Random_Player:public RandomPlayer<T> {
public:
    SUS_Random_Player(T symbol);
    void getmove(int& x, int& y);
};
template<typename T>
SUS_Board<T>::SUS_Board() {
    this->rows = this->columns = 3;
    this->board = new char* [this->rows];
    for (int i = 0; i < this->rows; i++) {
        this->board[i] = new char[this->columns];
        for (int j = 0; j < this->columns; j++) {
            this->board[i][j] = '.';
        }
    }
    this->n_moves = 0;
}
template<typename  T>
bool SUS_Board<T>::update_board(int x, int y, T mark) {
    if (this->n_moves >= 9) { this->n_moves++; return true; }
    if(x >=0 && x<=2  && y >=0 && y <=2 && this->board[x][y]=='.' ) {
        this->board[x][y]= mark;
        this->n_moves++;
        cnts++;
        return  true;
    }
    return  false;
}

template<typename T>
void SUS_Board<T>::display_board() {
    for (int i = 0; i < 3; i++) {
        cout << "\n| ";
        for (int j = 0; j < 3; j++) {
            cout << "(" << i << "," << j << ")";
            cout << setw(2) << this->board[i][j] << " |";
        }
        cout << "\n-----------------------------";
    }
    cout << endl;
}
template<typename T>
bool SUS_Board<T>::is_win() {
    int counter=0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 1; j++) {
            if (this->board[j][i] == 'S' && this->board[j + 1][i] == 'U' && this->board[j + 2][i] == 'S' )counter++; // columnO
            if (this->board[i][j] == 'S' && this->board[i][j + 1] == 'U' && this->board[i][j + 2] == 'S' )counter++;  // row
        }
    }
    if (this->board[0][0] == 'S' && this->board[1][1] == 'U' && this->board[2][2] == 'S')counter++;// \ check
    if (this->board[0][2] == 'S' && this->board[1][1] == 'U' && this->board[2][0] == 'S' )counter++;// / check
    if(counter>player1+player2) {
        if(this->n_moves%2)player1+=counter-(player1+player2);
        else player2+=counter-(player1+player2);
    }
    if (this->n_moves == 9) {
        if (player1>player2)return  true;
        else return  false;
    }
    else if (this->n_moves == 10) {
        if (player1 < player2)return  true;
        else return  false;
    }
    return false;
}
template<typename  T>
bool SUS_Board<T>::is_draw() {
    cout<<player1<<" "<<player2<<" " <<this->n_moves<<endl;
    return (player1==player2 && this->n_moves == 9);
}
template<typename  T>
bool SUS_Board<T>::game_is_over() {
    return is_win() || is_draw();
}
template <typename T>
SUS_Player<T>::SUS_Player(string name, T symbol) : Player<T>(name, symbol) {}
template <typename T>
void SUS_Player<T>::getmove(int& x, int& y) {
    if ( cnts< 9 ) {
        cout << "\nPlease enter your move x and y (0 to 2) separated by spaces: ";
        cin >> x >> y;
    }
}
template <typename T>
SUS_Random_Player<T>::SUS_Random_Player(T symbol) : RandomPlayer<T>(symbol) {
    this->dimension = 3;
    this->name = "Random Computer Player";
    srand(static_cast<unsigned int>(time(0)));  // Seed the random number generator
}

template <typename T>
void SUS_Random_Player<T>::getmove(int& x, int& y) {
    if (cnts < 9) {
        x = rand() % this->dimension;  // Random number between 0 and 2
        y = rand() % this->dimension;
    }
}
#endif //SUS_H
