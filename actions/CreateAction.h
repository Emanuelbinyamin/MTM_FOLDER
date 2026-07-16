#pragma once
#include "Action.h"
#include "Directory.h"

class CreateAction : public Action {
private:
    Directory* targetDir;
    std::string type;
    std::string name;

public:
    CreateAction(Directory* targetDir, const std::string& type, const std::string& name);
    ~CreateAction() override = default;
    void execute() const override;
};
