#pragma once
#include <vector>
using namespace std;

class Board{
private:
    int height;
    int width;
    vector<int> cells;

    int get_index(int x,int y) const;
public:
    // コンストラクタ 
    Board(int height,int width);

    int get_height() const;
    int get_width() const;

    // マスの情報の取得の取得
    int get_cell(int x,int y) const;

    // マスの情報の変更の変更
    void set_cell(int x,int y,int value);

    // 盤面を表示する関数
    void print_board(const Board& board) const;
};
