#pragma once
#include "Action.h"

class WriteAction : public Action {

    WriteAction() = default;
    void execute() const override;
};