#pragma once

namespace config {

    // 評価関数の設定
    extern const int SQUARE_WEIGHT; //同じ数字同士の隣接評価
    extern const int ADJACENCY_WEIGHT; // 正方形内の数字のまとまりを評価
    extern const int cn_wall_weight;
    extern const int square_wall_weight;
    extern const int rotate_weight;
    extern const int number_adjacency_weight;

    // 貪欲法の設定
    // extern const int TOP_K;

}