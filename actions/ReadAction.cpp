#include "ReadAction.h"
#include "Utilities.h"

ReadAction::ReadAction(TextFile *targetFile) : targetFile(targetFile) {
}

void ReadAction::execute() const {
    const auto& content = targetFile->ReadContent();
    Utilities::printFileContent(content);
}
