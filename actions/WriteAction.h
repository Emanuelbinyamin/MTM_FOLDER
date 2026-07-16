#pragma once
#include "Action.h"

class WriteAction : public Action {
private:
    std::string dirPath;
    std::string name;
    std::string content;

public:
    WriteAction(std::string dirPath, std::string name, std::string content);

    ~WriteAction() override = default;

    void execute() const override;
};
