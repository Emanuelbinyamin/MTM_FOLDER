#pragma once
#include "Action.h"
#include "File.h"

class SearchAction : public Action {
private:
    File *targetFile;
    std::string word;

public:
    SearchAction(File *targetFile, const std::string &word);

    ~SearchAction() override = default;

    void execute() const override;
};
