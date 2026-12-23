#include "HistoryAction.h"
#include "FileSystem.h"
#include "Utilities.h"

void HistoryAction::execute() const {
    const auto &historyVector = FileSystem::getInstance().history;
    std::vector<std::string> commands;
    for (const auto &action : historyVector) {
        commands.push_back(action->getCommandLine());
    }
    Utilities::printFileContent(commands);
}
