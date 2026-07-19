#include "ListAction.h"
#include "Utilities.h"
#include "File.h"

ListAction::ListAction(Directory *targetDir)
    : targetDir(targetDir) {
}

void ListAction::execute() const {
    const auto &files = targetDir->getFiles();
    std::vector<std::shared_ptr<File>> tempSharedFiles;

    for (const auto &file: files) {
        tempSharedFiles.push_back(std::shared_ptr<File>(file.get(), [](File*){})); // lambda function only for memory management
    }

    Utilities::ListFiles(tempSharedFiles);
}
