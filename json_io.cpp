#include "json_io.hpp"

#include "json.hpp"
#include <stdexcept>

using json=nlohmann::json;

Board JsonIo::load_board(const std::string& json_text){
    json data=json::parse(json_text);

    if(data.at("problem").is_null()){
        throw std::runtime_error("problem is null");
    }

    int size = data.at("problem").at("field").at("size");

    Board board(size, size);

    const json& entities = data.at("problem").at("field").at("entities");

    for(int y=0;y<size;y++){
        for(int x = 0;x<size;x++){
            int value = entities.at(y).at(x);

            board.set_cell(x,y,value);
        }
    }
    return board;
}

std::string JsonIo::save_operations(
const std::vector<Operation>& operations
){
    json data;
    data["ops"] = json::array();
    for (const Operation & op: operations){
        for(int r=0;r<op.rotation;r++){
            json operation;

            operation["x"] =  op.x;
            operation["y"] = op.y;
            operation["n"] = op.n;

            data["ops"].push_back(operation);
        }
    }
    return data.dump(4);
};
