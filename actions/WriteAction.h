#pragma once
#include "Action.h"
#include "File.h"

class WriteAction : public Action {
private:
    File *targetFile;
    std::string content;

public:
    WriteAction(File *targetFile, const std::string &content);

    ~WriteAction() override = default;

    void execute() const override;
};
