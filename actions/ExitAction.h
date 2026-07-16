#pragma once
#include "Action.h"

class ExitAction : public Action {
public:
    ExitAction() = default;

    ~ExitAction() override = default;

    void execute() const override;
};
