#include "SymbolicLink.h"

#include "Directory.h"
#include "TextFile.h"

SymbolicLink::SymbolicLink(const std::string &name, Directory *parent, const std::string &targetPath)
    : File(name, parent), targetPath(targetPath) {
}

bool SymbolicLink::isDir() const {
    return false;
}

File *SymbolicLink::getTarget() const {
    Directory* root = parent;
    while (root != nullptr && root->getParent() != nullptr) {
        root = root->getParent();
    }

    if (targetPath == "/" || targetPath.empty()) return root;

    // splits the path string
    std::vector<std::string> parts = Utilities::split(targetPath);

    //iterates down from the root.
    Directory *current = root;
    for (int i = 0; i < parts.size(); i++) {
        bool found = false;

        for (const auto &file: current->getFiles()) {
            if (file->getName() == parts[i]) {
                found = true;
                if (i == parts.size() - 1) {
                    auto* target = dynamic_cast<TextFile*>(file.get());
                    if (target == nullptr) {
                        throw std::runtime_error(Utilities::BrokenLinkMsg());
                    }
                    return target;
                }
                if (file->isDir()) {
                    // now we know it's a dir so static cast is legal
                    current = static_cast<Directory *>(file.get());;
                    break;
                } else {
                    throw std::runtime_error(Utilities::FileNotFoundMsg());
                }
            }
        }
        if (!found) {
            throw std::runtime_error(Utilities::BrokenLinkMsg());
        }
    }
    return nullptr;
}

std::unique_ptr<Action> SymbolicLink::CreateListAction(const BasicRequest &request) const {
    return getTarget()->CreateListAction(request);
}

std::unique_ptr<Action> SymbolicLink::CreateCreateAction(const CreateRequest &request) const {
    return getTarget()->CreateCreateAction(request);
}

std::unique_ptr<Action> SymbolicLink::CreateReadAction(const BasicRequest &request) const {
    return getTarget()->CreateReadAction(request);
}

std::unique_ptr<Action> SymbolicLink::CreateWriteAction(const ContentRequest &request) const {
    return getTarget()->CreateWriteAction(request);
}

std::unique_ptr<Action> SymbolicLink::CreateDeleteAction(const BasicRequest &request) const {
    return getTarget()->CreateDeleteAction(request);
}

std::unique_ptr<Action> SymbolicLink::CreateSearchAction(const ContentRequest &request) const {
    return getTarget()->CreateSearchAction(request);
}
