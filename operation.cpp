#include "operation.hpp"
#include "algorithm"
#include "board.cpp"

// 操作を実行する
Board OperationManager::execute(const Board& board, const Operation& op) {

    Board current_board = board;

    for(int r = 0; r < op.rotation; r++) {

        Board next_board = current_board;

        for(int y = 0; y < op.n; y++) {
            for(int x = 0; x < op.n; x++) {

                int new_x = op.n - 1 - y;
                int new_y = x;

                int value = current_board.get_cell(op.x + x, op.y + y);

                next_board.set_cell(
                    op.x + new_x,
                    op.y + new_y,
                    value
                );
            }
        }

        current_board = next_board;
    }

    return current_board;
}


vector <Operation> OperationManager::generate_all(const Board& board){
    vector<Operation> operations;

    int height = board.get_height();
    int width = board.get_width();

    // 正方形の一辺の長さ
    for(int n=2;n<=min(height,width);n++){

        // 左上の座標
        for(int y=0;y<=height-n;y++){
            for(int x=0;x<=width-n;x++){

                // 回転回数
                for(int rotation=1;rotation<=3;rotation++){
                    Operation op={x,y,n,rotation};

                    operations.push_back(op);
                }
            }
        }
    }

    return operations;
};