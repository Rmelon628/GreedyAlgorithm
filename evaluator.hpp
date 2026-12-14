#pragma once
#include "board.hpp"

class Evalutor{
public:
    // 盤面全体の評価
    double evaluate(const Board& board,const int num=3,const int number=8);

private:
    // 同じ数字同士の距離を評価
    double evaluate_distance(const Board& board);

    // 正方形内の数字のまとまりを評価　正方形が外にあればあるほど高得点
    double evaluate_square(const Board& board,const int num = 8);

    //同じ数字同士の隣接評価
    double evaluate_adjaceny(const Board& board,const int num=3);

    //できた数字同士がバラバラならばマイナス評価

    
    //マイナス評価を与えて与えてプラス与える時は開放グライドパガキぐらい与える
    //ビジュアライザにもよるけど今個人的には二次関数ぐらいを描くものが(プラスマイナス)いいドパガキになるのではと思う．
};
