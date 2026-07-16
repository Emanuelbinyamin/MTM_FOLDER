#include "Directory.h"

Directory::Directory(std::string name, Directory *parent) {
    this->name = std::move(name);
    this->parent = parent;
}

std::unique_ptr<Action> Directory::CreateReadAction(const BasicRequest &request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}

std::unique_ptr<Action> Directory::CreateWriteAction(const ContentRequest &request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}
