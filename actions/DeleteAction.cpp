#include "DeleteAction.h"

DeleteAction::DeleteAction(Directory *targetDir, const std::string &name)
    : targetDir(targetDir), name(name) {
}


void DeleteAction::execute() const {
    targetDir->removeFile(name);
}