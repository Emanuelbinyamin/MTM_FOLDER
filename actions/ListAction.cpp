#include "ListAction.h"

ListAction::ListAction(Directory *targetDir)
    : targetDir(targetDir) {
}

void ListAction::execute() const {
    const auto &files = targetDir->getFiles();

    for (const auto &file: files) {
        std::cout << " - " << file->getName() << std::endl;
    }
}
