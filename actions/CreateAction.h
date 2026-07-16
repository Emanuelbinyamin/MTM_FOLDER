#pragma once
#include "Action.h"

class CreateAction : public Action {
private:
    std::string type;
    std::string dirPath;
    std::string name;

public:
    CreateAction(std::string type,std::string dirPath,std::string name);

    ~CreateAction() override = default;

    void execute() const override;
};
