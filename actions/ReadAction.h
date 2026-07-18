#pragma once
#include "Action.h"
#include "TextFile.h"

class ReadAction : public Action {
private:
    TextFile *targetFile;

public:
    explicit ReadAction(TextFile *targetFile);

    ~ReadAction() override = default;

    void execute() const override;
};
