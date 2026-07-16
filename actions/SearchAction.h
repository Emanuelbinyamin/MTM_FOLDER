#pragma once
#include "Action.h"

class SearchAction : public Action {
private:
    std::string dirPath;
    std::string name;
    std::string word;

public:
    SearchAction(std::string dirPath, std::string name, std::string word);

    ~SearchAction() override = default;

    void execute() const override;
};
