#include "SymbolicLink.h"
#include "Utilities.h"
#include "FileSystem.h"
#include "Directory.h"
#include "TextFile.h"

SymbolicLink::SymbolicLink(const std::string &name, Directory *parent, const std::string &targetPath)
    : File(name, parent), targetPath(targetPath) {
}

File *SymbolicLink::getTarget() const {
    File* target = FileSystem::getInstance().getFileByAbsolutePath(targetPath);

    if (target == nullptr) {
        throw std::runtime_error(Utilities::BrokenLinkMsg());
    }

    if (target->isDir() || target->isSymLink()) {
        throw std::runtime_error(Utilities::TypeErrorMsg());
    }

    return target;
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
    return std::make_unique<DeleteAction>(parent, request.fileName);
}

std::unique_ptr<Action> SymbolicLink::CreateSearchAction(const ContentRequest &request) const {
    return getTarget()->CreateSearchAction(request);
}
