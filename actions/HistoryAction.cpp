#include "HistoryAction.h"
#include "FileSystem.h"

void HistoryAction::execute() const {
    const auto &historyVector = FileSystem::getInstance().history;

    for (const auto &action: historyVector) {
        std::cout << action->getCommandLine() << std::endl;
    }
}
