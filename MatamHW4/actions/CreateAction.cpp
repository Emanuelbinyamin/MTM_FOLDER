#include "CreateAction.h"
#include <utility>
#include "FileSystem.h"
#include "TextFile.h"
#include "Directory.h"
#include "SymbolicLink.h"
#include "Utilities.h"
#include "File.h"

CreateAction::CreateAction(Directory *targetDir, const std::string &type, const std::string &name,
                           const std::string &targetPath)
    : targetDir(targetDir), type(type), name(name), targetPath(targetPath) {
}

void CreateAction::execute() const {
    // no doubles
    for (const auto &file: targetDir->getFiles()) {
        if (file->getName() == name) {
            throw std::runtime_error(Utilities::commandErrorMsg());
        }
    }

    if (type == "directory") {
        std::unique_ptr<File> newDir = std::make_unique<Directory>(name, targetDir);
        targetDir->addFile(std::move(newDir));
    } else if (type == "textfile") {
        std::unique_ptr<File> newText = std::make_unique<TextFile>(name, targetDir);
        targetDir->addFile(std::move(newText));
    } else if (type == "symlink") {
        File *targetFile = FileSystem::getInstance().getFileByAbsolutePath(targetPath);
        if (targetFile == nullptr) {
            throw std::runtime_error(Utilities::FileNotFoundMsg());
        }
        if (targetFile != nullptr) {
            if (targetFile->isDir() || targetFile->isSymLink()) {
                throw std::runtime_error(Utilities::TypeErrorMsg());
            }
        }
        std::unique_ptr<File> newSymlink = std::make_unique<SymbolicLink>(name, targetDir, targetPath);
        targetDir->addFile(std::move(newSymlink));
    } else {
        throw std::runtime_error(Utilities::TypeErrorMsg());
    }
}
