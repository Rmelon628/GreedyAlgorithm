#include "board.hpp"
#include <stdexcept>
#include <iostream>

// コンストラクタ
Board::Board(int height,int width) : height (height),width(width),cells(height*width,0){
    
}

// 座標を配列の番号に変換
int Board::get_index(int x , int y) const {
    if(x < 0 || x>=width || y<0 || y>=height){
        throw std::out_of_range("Board coordinate out of range");
    }
    return y* width +x;
}

// 盤面の高さを取得
int Board::get_height() const{
    return height;
}

// 盤面の横幅を取得
int Board::get_width() const {
    return  width;
}

// マスの情報を取得
int Board::get_cell(int x,int y) const{
    return cells[get_index(x,y)];
}

// マスの情報を変更
void Board::set_cell(int x,int y,int value){
    cells[get_index(x,y)] = value;
}

// 盤面を表示する関数
void Board::print_board(const Board& board) const{

    for(int y = 0; y < board.get_height(); y++) {
        for(int x = 0; x < board.get_width(); x++) {
            cout << board.get_cell(x, y) << "\t";
        }
        cout << endl;
    }
}