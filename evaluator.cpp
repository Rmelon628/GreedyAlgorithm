#include "evaluator.hpp"

#include <unordered_map>
#include <vector>
#include <utility>

#include <cstdlib> 

double Evalutor::evaluate(
    const Board& board,
    const Operation& operation,
    const int square_weight,
    const int adjacency_weight,
    const int cn_wall_weight,
    const int square_wall_weight, 
    const int rotate_weight,
    const int number_adjacency_weight
){
    double distance_score = evaluate_distance(board);
    double square_score = evaluate_square(board,square_weight);
    double adjcency_score = evaluate_adjaceny(board,adjacency_weight);
    double evaluate_cn_wall_score = evaluate_cn_wall(board,cn_wall_weight);
    double evaluate_square_wall_score = evaluate_square_wall(board,square_wall_weight);
    double evaluate_rotate_score = evaluate_rotate(operation,rotate_weight);
    double evaluate_number_adjacency_weight = evaluate_number_adjacency(board,number_adjacency_weight);
    return distance_score + square_score + adjcency_score + evaluate_cn_wall_score + evaluate_square_wall_score + evaluate_rotate_score + evaluate_number_adjacency_weight;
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

            int x2 = coords[1].first;
            int y2 = coords[1].second;

            int distance = std::abs(x1-x2) + std::abs(y1-y2);

            if (distance == 1){
                adjacency_score += adjacency_weight; //numの値は調整する
            }
        }
    }

    return adjacency_score;
}
//できた数字同士が端っこにいればいるほど高評価　真ん中に近ければマイナス評価
double Evalutor::evaluate_cn_wall(const Board& board,const int cn_wall_weight ){
    double score = 0.0;

    int height = board.get_height();
    int width = board.get_width();

    for(int x=0; x<height -1;x++){
        for(int y=0; y<width -1;y++){
            int current = board.get_cell(x,y);

            int bottom_cell = board.get_cell(x,y+1);
            int right_cell = board.get_cell(x+1,y);

            if(current == bottom_cell || current ==right_cell ){
                int wall_distance = min(min(x,y),min(width-1-x,height-1-(y+1)));
                score += (-wall_distance + cn_wall_weight);
            }
        }
    }

    return score;
};

// 正方形内の数字のまとまりを評価　ver.正方形が外にあればあるほど高得点　真ん中に近ければマイナス評価
double Evalutor::evaluate_square_wall(const Board& board, const int square_wall_weight){

    double score = 0.0;

    int height = board.get_height();
    int width = board.get_width();

    for(int x = 0; x < height - 1; x++){
        for(int y = 0; y < width - 1; y++){

            int A = board.get_cell(x,y);
            int B = board.get_cell(x,y+1);
            int C = board.get_cell(x+1,y);
            int D = board.get_cell(x+1,y+1);

            bool horizontal = (A == B && C == D && A != C);
            bool vertical = (A == C && B == D && A != B);

            if(horizontal || vertical){

                int distance_wall = min(
                    min(
                        x,
                        y
                    ),
                    min(
                        height - 2 - x,
                        width - 2 - y
                    )
                );

                score += (-distance_wall + square_wall_weight);
            }
        }
    }

    return score;
}

//回転しすぎをちょいとマイナス評価にする．
double Evalutor::evaluate_rotate(const Operation& operation ,const int rotate_weight){
    return  -(operation.rotation-1) * rotate_weight;
};

//25 108 25 108 のようにあいそうで会わないものを最大限にマイナスにしてみるとか？最後に近い当たり中間から最後あたりはマイナス評価高めでいく．はじめらへんにもつける．最後あたりは評価低めでいいと思う
double Evalutor::evaluate_number_adjacency(const Board& board,const int number_adjacency_weight){
    double score = 0.0;

    int height = board.get_height();
    int width = board.get_width();

    for(int x=0;x<height -3;x++){
        for(int y=0; y<width -3;y++){
            int current = board.get_cell(x,y);
            int BottomCell = board.get_cell(x+1,y);
            int TwoBottomCell = board.get_cell(x+2,y);
            int ThreeBottomCell = board.get_cell(x+3,y);
            int RightCell = board.get_cell(x,y+1);
            int TwoRightCell     = board.get_cell(x,y+2);
            int ThreeRightCell   = board.get_cell(x,y+3);

            if ((current == TwoBottomCell )&& (BottomCell ==ThreeBottomCell)){
                score += -number_adjacency_weight;
            }
            if((current == TwoRightCell)&&(RightCell == ThreeRightCell)){
                score += -number_adjacency_weight;
            }

        }
    }
    return score;
}

