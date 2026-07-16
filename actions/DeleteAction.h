#pragma once
#include "Action.h"
#include "Directory.h"

class DeleteAction : public Action {
private:
    Directory *targetDir;
    std::string name;

public:
    DeleteAction(Directory *targetDir, const std::string &name);

    ~DeleteAction() override = default;

    void execute() const override;
};
