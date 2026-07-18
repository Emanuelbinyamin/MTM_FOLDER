#include "ReadAction.h"
#include "Utilities.h"
#include "Directory.h"
#include "TextFile.h"

ReadAction::ReadAction(File *targetFile) : targetFile(targetFile) {
}

void ReadAction::execute() const {
    if (targetFile->isDir()) {
        Directory* dir = static_cast<Directory*>(targetFile);
        const auto &files = dir->getFiles();
        for (const auto& file : files){
            std::cout << " - " << file->getName() << std::endl;
        }
    } else {
        TextFile* text = static_cast<TextFile*>(targetFile);
        Utilities::printFileContent(text->ReadContent());
    }
}
