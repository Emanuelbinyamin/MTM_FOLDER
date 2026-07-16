#pragma once
#include "Action.h"
#include "Directory.h"

class ListAction : public Action {
private:
    Directory *targetDir;

public:
    explicit ListAction(Directory *targetDir);

    ~ListAction() override = default;

    void execute() const override;
};
