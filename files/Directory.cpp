#include "Directory.h"

Directory::Directory(std::string name, Directory *parent) {
    this->name = std::move(name);
    this->parent = parent;
}