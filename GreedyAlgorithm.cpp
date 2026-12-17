#include "GreedyAlgorithm.hpp"

#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

std::vector<Solveresult> Algorithm::generate_initial_candidates(const Board& initial_board){
    std::array<std::vector<Solveresult>,3>candidates;
    std::vector<Operation> all_operations = OperationManager::generate_all(initial_board);

    for(const Operation& operation : all_operations){
        Board next_board = OperationManager::execute(initial_board,operation);

        double score = evalutor.evaluate(next_board,operation);

        int index = operation.rotation - 1;

        candidates[index].push_back({
            next_board,{operation},score
        });
    }

    std::vector<Solveresult> result;

    for(int i=0;i<3;i++){
        std::sort(
            candidates[i].begin(),
            candidates[i].end(),
            [](const Solveresult& a,const Solveresult& b){
            return a.score > b.score;
            }
        );

        int count = std::min(2,static_cast<int>(candidates[i].size()));

        for(int j=0;j<count;j++){
            result.push_back(candidates[i][j]);
        }
    }
    return result;
}   

Solveresult Algorithm::solve_greedy(const Solveresult& initial_candidate){
    Solveresult current = initial_candidate;

    while(true){
        std::vector<Operation> all_generations = OperationManager::generate_all(current.final_board);

        double best_score = current.score;
        Board best_board = current.final_board;
        Operation best_operation{};

        bool improved = false;

        for(const Operation& operation : all_generations){
            Board next_board = OperationManager::execute(current.final_board,operation);

            double score = evalutor.evaluate(next_board,operation);

            if(score > best_score){
                best_score = score;
                best_board = next_board;
                best_operation = operation;

                improved = true;
            }
        }


        if(!improved){
            break;
        }
        current.final_board = best_board;
        current.score = best_score;
        current.operations.push_back(best_operation);
    }

    return current;
}

Solveresult Algorithm::solve(const Board& initial_board){
    std::vector<Solveresult> candidates = generate_initial_candidates(initial_board);
    if(candidates.empty()){
       throw std::runtime_error("初期候補がありません");
    }
    Solveresult best_result = candidates[0];

    for(const Solveresult& candidates : candidates){
        Solveresult result = solve_greedy(candidates);

        if(result.score > best_result.score){
            best_result = result;
        }
    }

    return best_result;
}