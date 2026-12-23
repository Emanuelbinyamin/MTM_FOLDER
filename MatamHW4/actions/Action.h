#pragma once
#include <string>
#include <iostream>

class Action {
protected:
    std::string commandLine;

public:
    virtual ~Action() = default;

    /**
     * @brief Executes the action
     */
    virtual void execute() const = 0;

    void setCommandLine(const std::string &cmd) { commandLine = cmd; }
    std::string getCommandLine() const { return commandLine; }
};
