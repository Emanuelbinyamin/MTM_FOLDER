#pragma once
#include "Action.h"

class ExitAction : public Action {
private:

public:
    ExitAction()=default;
    ~ExitAction() override = default;
    void execute() const override;
};