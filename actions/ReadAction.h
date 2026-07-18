#pragma once
#include "Action.h"
#include "File.h"

class ReadAction : public Action {
private:
    File *targetFile;

public:
    explicit ReadAction(File *targetFile);

    ~ReadAction() override = default;

    void execute() const override;
};
