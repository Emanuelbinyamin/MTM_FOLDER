#include "CreateAction.h"
#include "TextFile.h"

CreateAction::CreateAction(Directory *targetDir, const std::string &type, const std::string &name)
    : targetDir(targetDir), type(type), name(name) {
}

void CreateAction::execute() const {
    if (type == "dir") {
        std::unique_ptr<File> newDir = std::make_unique<Directory>(name, targetDir);
        targetDir->addFile(std::move(newDir));
    } else if (type == "text") {
        std::unique_ptr<File> newText = std::make_unique<TextFile>(name, targetDir);
        targetDir->addFile(std::move(newText));
    } else {
        throw std::runtime_error(Utilities::TypeErrorMsg());
    }
}
