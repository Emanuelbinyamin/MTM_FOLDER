#pragma once
#include "Action.h"

class DeleteAction : public Action {
private:
    std::string dirPath;
    std::string name;
public:
    DeleteAction(std::string dirPath,std::string name);

    ~DeleteAction() override = default;

    void execute() const override;
};