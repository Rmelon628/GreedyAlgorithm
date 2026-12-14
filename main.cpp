#include <iostream>
#include <fstream>
#include <string>

#include "board.hpp"
#include "operation.hpp"
#include "evaluator.hpp"
#include "GreedyAlgorithm.hpp"
#include "json_io.hpp"

#include <cstdlib>

using namespace std;

int main(){
    system("chcp 65001 > nul");
    try{
        // ① JSONファイルを開く
        ifstream input_file("input3.json");

        if(!input_file.is_open()){
            cerr << "入力ファイルを開けませんでした。" << endl;
            return 1;
        }

        // ② JSONファイルの内容を文字列として取得
        string json_text(
            (istreambuf_iterator<char>(input_file)),
            istreambuf_iterator<char>()
        );

        input_file.close();

        // ③ JSONから盤面を生成
        Board initial_board = JsonIo::load_board(json_text);
        
        cout<<"正方形内の数字のまとまりを評価の値は何にしますか？デフォルトは3です．"<<endl;

        int num;
        cin >> num;

        cout<<"同じ数字同士の距離を評価の値は何にしますか？ デフォルトは8です．"<<endl;

        int number;
        cin>> number;
        cout << "初期盤面：" << endl;
        initial_board.print_board(initial_board);

        // ④ 貪欲法を実行
        Algorithm algorithm;

        cout << "探索を開始します..." << endl;

        Solveresult result = algorithm.solve(initial_board);

        // ⑤ 結果を表示
        cout << "探索が終了しました。" << endl;

        cout << "最終評価値：" << result.score << endl;

        cout << "操作回数：" << result.operations.size() << endl;

        cout << "最終盤面：" << endl;
        result.final_board.print_board(result.final_board);

        // ⑥ 操作履歴をJSON形式で保存
        string output_json = JsonIo::save_operations(result.operations);

        ofstream output_file("output.json");

        if(!output_file.is_open()){
            cerr << "出力ファイルを開けませんでした。" << endl;
            return 1;
        }

        output_file << output_json;

        output_file.close();

        cout << "操作履歴をoutput.jsonに保存しました。" << endl;

        return 0;
    }
    catch(const std::exception& e){

        cerr << "エラーが発生しました：" << endl;
        cerr << e.what() << endl;

        return 1;
    }
}
