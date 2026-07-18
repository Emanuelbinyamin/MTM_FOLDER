#include "CreateAction.h"

#include <utility>
#include "TextFile.h"
#include "Directory.h"
#include "SymbolicLink.h"

CreateAction::CreateAction(Directory* targetDir, const std::string& type, const std::string& name, const std::string& targetPath)
    : targetDir(targetDir), type(type), name(name), targetPath(targetPath) {
}

void CreateAction::execute() const {
    if (type == "dir") {
        std::unique_ptr<File> newDir = std::make_unique<Directory>(name, targetDir);
        targetDir->addFile(std::move(newDir));
    } else if (type == "text") {
        std::unique_ptr<File> newText = std::make_unique<TextFile>(name, targetDir);
        targetDir->addFile(std::move(newText));
    } else if (type == "symlink") {
        std::unique_ptr<File> newSymlink = std::make_unique<SymbolicLink>(name, targetDir, targetPath);
        targetDir->addFile(std::move(newSymlink));
    } else {
        throw std::runtime_error(Utilities::TypeErrorMsg());
    }
}
