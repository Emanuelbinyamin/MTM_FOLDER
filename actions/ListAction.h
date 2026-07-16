#pragma once
#include "Action.h"

class ListAction : public Action {
private:
    std::string dirPath;

public:
    explicit ListAction(std::string dirPath);

    ~ListAction() override = default;

    void execute() const override;
};
