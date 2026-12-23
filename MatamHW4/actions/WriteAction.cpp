#include "WriteAction.h"
#include "Utilities.h"

WriteAction::WriteAction(TextFile *targetFile, const std::string &content) : targetFile(targetFile), content(content) {
}

void WriteAction::execute() const {
    targetFile->WriteContent(content);
}
