#include "ReadAction.h"
#include "Utilities.h"
#include "Directory.h"
#include "TextFile.h"
#include "File.h"

ReadAction::ReadAction(File *targetFile) : targetFile(targetFile) {
}

void ReadAction::execute() const {
    if (targetFile->isDir()) {
        Directory* dir = static_cast<Directory*>(targetFile);
        const auto &files = dir->getFiles();
        std::vector<std::shared_ptr<File>> tempSharedFiles;

        for (const auto &file: files) {
            tempSharedFiles.push_back(std::shared_ptr<File>(file.get(), [](File*){})); // lambda function only for memory management
        }

        Utilities::ListFiles(tempSharedFiles);
    } else {
        TextFile* text = static_cast<TextFile*>(targetFile);
        Utilities::printFileContent(text->ReadContent());
    }
}
