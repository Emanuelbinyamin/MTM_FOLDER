#pragma once
#include "Action.h"
#include "Directory.h"

class CreateAction : public Action {
private:
    Directory* targetDir;
    std::string type;
    std::string name;
    std::string targetPath; // for symLink

public:
    CreateAction(Directory* targetDir, const std::string& type, const std::string& name, const std::string& targetPath);
    ~CreateAction() override = default;
    void execute() const override;
};
