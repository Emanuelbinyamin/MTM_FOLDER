#pragma once
#include "Action.h"

class ReadAction : public Action {
private:
    std::string dirPath;
    std::string name;

public:
    ReadAction(std::string dirPath, std::string name);

    ~ReadAction() override = default;

    void execute() const override;
};
