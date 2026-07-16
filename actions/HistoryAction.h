#pragma once
#include "Action.h"

class HistoryAction : public Action {
public:
    void execute() const override;

    HistoryAction() = default;

    ~HistoryAction() override = default;
};
