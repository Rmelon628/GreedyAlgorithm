#include "evaluator.hpp"

#include <unordered_map>
#include <vector>
#include <utility>

#include <cstdlib>

double Evalutor::evaluate(const Board& board){
    double distance_score = evaluate_distance(board);
    double square_score = evaluate_square(board);

    return distance_score + square_score;
};

// 同じ数字同士の距離を評価
double Evalutor::evaluate_distance(const Board& board){

     // 数字ごとの座標を保存する
    std::unordered_map<int,std::vector<std::pair<int,int>>>positions;

    for(int x=0;x<board.get_height();x++){
        for(int y=0;y < board.get_width(); y++){
            int value = board.get_cell(x,y);

            //数字と座標を保存
            positions[value].push_back({x,y});
        }
    }

    int distance_sum =0;

    for(const auto& entry : positions){
        const auto& coords =entry.second;

        if(coords.size() == 2){
            int x1 = coords[0].first;
            int y1 = coords[0].second;

            int x2 = coords[1].first;
            int y2 = coords[1].second;

            //マンハッタン距離
            int distance = std::abs(x1 - x2) + std::abs(y1-y2);

            distance_sum +=distance;
        }
    }

    return -distance_sum;
};

double evaluate_square(const Board& board){
    //構想を後で考える．
};