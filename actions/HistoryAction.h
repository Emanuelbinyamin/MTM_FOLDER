#pragma once
#include "Action.h"

class HistoryAction : public Action {
private:

public:
    void execute() const override;

    HistoryAction() = default;

    ~HistoryAction() override = default;
};
