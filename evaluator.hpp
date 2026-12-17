#pragma once
#include "board.hpp"
#include "config.hpp"
#include "operation.hpp"

class Evalutor{
public:
    // 盤面全体の評価
    double evaluate(
        const Board& board,
        const Operation& Operation,
        int square_weight = config::SQUARE_WEIGHT,
        int adjacency_weight = config::ADJACENCY_WEIGHT,
        int cn_wall_weight = config::cn_wall_weight,
        int square_wall_weight =config::square_wall_weight,
        int rotate_weight =config::rotate_weight,
        int number_adjacency_weight =config::number_adjacency_weight
    );

private:
    // 同じ数字同士の距離を評価
    double evaluate_distance(const Board& board);

    // 正方形内の数字のまとまりを評価　(2かけ2なら高評価.3かけ3なら少し評価,４かけ４ならちょいと評価)
    double evaluate_square(const Board& board,int adjacency_weight);

    //同じ数字同士の隣接評価 
    double evaluate_adjaceny(const Board& board,int square_weight);

    //できた数字同士がマップ上でバラバラならばマイナス評価(端っこにいればいるほど高評価)　真ん中に近ければマイナス評価
    double evaluate_cn_wall(const Board& board,int cn_wall_weight); //cn = couple_number

    // 正方形内の数字のまとまりを評価　ver.正方形が外にあればあるほど高得点　真ん中に近ければマイナス評価
    double evaluate_square_wall(const Board& Board,int square_wall_weight);
    
    //マイナス評価を与えて，プラス与える時は開放グライドパガキぐらい与える
    //ビジュアライザにもよるけど今個人的には二次関数ぐらいを描くものが(プラスマイナス)いいドパガキになるのではと思う．

    //回転しすぎをちょいとマイナス評価にする．
    double evaluate_rotate(const Operation& operations,int rotate_weight);

    //25 108 25 108 のようにあいそうで会わないものを最大限にマイナスにしてみるとか？最後に近い当たり中間から最後あたりはマイナス評価高めでいく．はじめらへんにもつける．最後あたりは評価低めでいいと思う．
    double evaluate_number_adjacency(const Board& board,int number_adjacency_weight);


};
