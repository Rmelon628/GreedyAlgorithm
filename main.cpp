#include <iostream>
#include "operation.cpp"



using namespace std;

int main() {

    // 10×10の盤面を作成
    Board board(10, 10);

    // 盤面に数字を設定
    int value = 1;

    for(int y = 0; y < 10; y++) {
        for(int x = 0; x < 10; x++) {
            board.set_cell(x, y, value++);
        }
    }

    // 回転前の盤面を表示
    cout << "回転前の盤面:" << endl;
    print_board(board);

    // 操作を指定
    Operation op = {0, 0, 3, 1};

    cout << endl;
    cout << "操作内容:" << endl;
    cout << "左上の座標: (" << op.x << ", " << op.y << ")" << endl;
    cout << "範囲: " << op.n << "×" << op.n << endl;
    cout << "回転角度: " << op.rotation * 90 << "度" << endl;

    // 操作を実行
    Board next_board = OperationManager::execute(board, op);

    // 回転後の盤面を表示
    cout << endl;
    cout << "回転後の盤面:" << endl;
    print_board(next_board);

    return 0;
}