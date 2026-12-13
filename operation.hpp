#pragma once
#include "board.hpp"
#include <vector>

struct Operation
{
    int x;
    int y;
    int n;
    int rotation;
};

class OperationManager{
public:
     // 操作を実行する
    static Board execute(const Board& board, const Operation& op);

    // すべての操作候補を生成する
    static std::vector<Operation> generate_all(const Board& board);
};
