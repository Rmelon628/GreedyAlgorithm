#pragma once

#include "operation.hpp"
#include "board.hpp"

#include <string>
#include <vector>

class JsonIo{
public:
    static Board load_board(const std::string& json_text);

    static std::string save_operations(const std::vector<Operation>& operations);
};