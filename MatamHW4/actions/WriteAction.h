#pragma once
#include "Action.h"
#include "TextFile.h"

class WriteAction : public Action {
private:
    TextFile *targetFile;
    std::string content;

public:
    WriteAction(TextFile *targetFile, const std::string &content);

    ~WriteAction() override = default;

    void execute() const override;
};
