#pragma once 

#include "board.hpp"
#include "operation.hpp"
#include "evaluator.hpp"

#include <vector>

//貪欲法の結果を保存する構造体

struct Solveresult
{
    Board final_board;
    std::vector<Operation> operations;
    double score;
};

// アルゴリズム全体を管理するクラス
class Algorithm{
public:
// アルゴリズム全体を実行
    Solveresult solve(const Board& initial_board);

private:
// 初期候補を作成
    std::vector<Solveresult> generate_initial_candidates(const Board& initial_board);
// 一つの盤面から貪欲方を実行する
    Solveresult solve_greedy(const Solveresult& initial_candidate);
//評価関数
    Evalutor evalutor;
};


