#include "evaluator.hpp"

#include <unordered_map>
#include <vector>
#include <utility>

#include <cstdlib> 

double Evalutor::evaluate(const Board& board,const int square_weight,const int adjacency_weight){
    double distance_score = evaluate_distance(board);
    double square_score = evaluate_square(board,square_weight);
    double adjcency_score = evaluate_adjaceny(board,adjacency_weight);
    return distance_score + square_score + adjcency_score;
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

double Evalutor::evaluate_square(const Board& board,const int square_weight){
    double square_score = 0;

    for(int x=0;x<board.get_height()-1;x++){
        for(int y=0; y<board.get_width()-1;y++){
            int A = board.get_cell(x,y);
            int B = board.get_cell(x,y+1);
            int C = board.get_cell(x+1,y);
            int D = board.get_cell(x+1,y+1);

            bool horizontal = (A == B && C==D && A!=C);

            bool vectical =(A==C && B==D && A!=B);

            if (horizontal || vectical){
                square_score += square_weight;
            }
        }
    }

    return square_score;
};

double Evalutor::evaluate_adjaceny(const Board& board,const int adjacency_weight){
    std::unordered_map<int,std::vector<std::pair<int,int>>> positions;

    for(int x=0; x<board.get_height(); x++){
        for(int y=0; y<board.get_width();y++){

            int value = board.get_cell(x,y);

            positions[value].push_back({x,y});
        }
    }

    double adjacency_score = 0;

    for(const auto& entry : positions){
        const auto& coords = entry.second;

        if(coords.size() == 2){
            int x1 = coords[0].first;
            int y1 = coords[0].second;

            int x2 = coords[0].first;
            int y2 = coords[0].second;

            int distance = std::abs(x1-x2) + std::abs(y1-y2);

            if (distance == 1){
                adjacency_score += adjacency_weight; //numの値は調整する
            }
        }
    }

    return adjacency_score;
}