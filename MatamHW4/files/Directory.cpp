#include "Directory.h"
#include "Utilities.h"

Directory::Directory(const std::string &name, Directory *parent) : File(name, parent) {
}

std::unique_ptr<Action> Directory::CreateReadAction(const BasicRequest &request) const {
    return std::make_unique<ReadAction>(const_cast<Directory*>(this));
}

std::unique_ptr<Action> Directory::CreateWriteAction(const ContentRequest &request) const {
    throw std::runtime_error(Utilities::TypeErrorMsg());
}

std::unique_ptr<Action> Directory::CreateListAction(const BasicRequest &request) const {
    return std::make_unique<ListAction>(const_cast<Directory*>(this));
}

std::unique_ptr<Action> Directory::CreateDeleteAction(const BasicRequest &request) const {
    return std::make_unique<DeleteAction>(const_cast<Directory*>(this), request.fileName);
}

std::unique_ptr<Action> Directory::CreateCreateAction(const CreateRequest &request) const {
    return std::make_unique<CreateAction>(const_cast<Directory*>(this), request.type, request.name, request.targetPath);
}

std::unique_ptr<Action> Directory::CreateSearchAction(const ContentRequest &request) const {
      return std::make_unique<SearchAction>(const_cast<Directory*>(this), request.content);
}

void Directory::addFile(std::unique_ptr<File> file) {
    files.push_back(std::move(file));
}

void Directory::removeFile(const std::string &fileName) {
    for (auto it = files.begin(); it != files.end(); ++it) {
        if ((*it)->getName() == fileName) {
            if ((*it)->isDir()) {
                Directory* dir = static_cast<Directory *>((*it).get());
                if (dir->files.size() != 0) {
                    throw std::runtime_error(Utilities::DirectoryNotEmptyMsg());
                }
            }
            files.erase(it);
            return;
        }
    }
    throw std::runtime_error(Utilities::FileNotFoundMsg());
}

const std::vector<std::unique_ptr<File> > &Directory::getFiles() const {
    return files;
}
