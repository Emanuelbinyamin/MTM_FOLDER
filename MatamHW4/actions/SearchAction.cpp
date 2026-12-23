#include "SearchAction.h"
#include "Directory.h"
#include "SymbolicLink.h"
#include "TextFile.h"
#include "Utilities.h"
#include "File.h"

SearchAction::SearchAction(File *targetFile, const std::string &word) : targetFile(targetFile), word(word) {
}

std::string getPath(const File* file) {
    if (file->getParent() == nullptr){ return "/"; }
    std::string path = "";
    while (file->getParent() != nullptr) {
        path = "/" + file->getName() + path;
        file = file->getParent();
    }
    return path;
}

void RecursiveSearch(const Directory* dir, const std::string& word) {
    const auto &files = dir->getFiles();
    for (const auto& file : files){
        if (file->isSymLink()) {
            continue;
        }
        if (file->isDir()) {
            Directory* directory = static_cast<Directory*>(file.get());
            RecursiveSearch(directory, word);
        } else {
            TextFile* textFile = static_cast<TextFile *>(file.get());
            const std::vector<std::string>& lines = textFile->ReadContent();
            for (const std::string& line : lines) {
                if (line.find(word) != std::string::npos) { // value find returns when not found
                    Utilities::printFileContent({getPath(textFile)});
                    break;
                }
            }
        }
    }
}

void SearchAction::execute() const {
    if (targetFile->isDir()) {
        Directory* dir = static_cast<Directory*>(targetFile);
        RecursiveSearch(dir, word);
    } else {
        TextFile* textFile = static_cast<TextFile *>(targetFile);
        const std::vector<std::string>& lines = textFile->ReadContent();
        for (const std::string& line : lines) {
            if (line.find(word) != std::string::npos) { // value find returns when not found
                Utilities::printFileContent({line});;
            }
        }
    }
}
