#pragma once
#include "board.hpp"

class Evalutor{
public:
    // 盤面全体の評価
    double evaluate(const Board& board);

private:
    // 同じ数字同士の距離を評価
    double evaluate_distance(const Board& board);

    // 正方形内の数字のまとまりを評価
    double evaluate_square(const Board& board);
};
