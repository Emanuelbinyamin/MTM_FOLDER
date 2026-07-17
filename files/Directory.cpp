#include "Directory.h"

Directory::Directory(const std::string &name, Directory *parent) : File(name, parent) {
}

std::unique_ptr<Action> Directory::CreateReadAction(const BasicRequest &request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}

std::unique_ptr<Action> Directory::CreateWriteAction(const ContentRequest &request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}

void Directory::addFile(std::unique_ptr<File> file) {
    files.push_back(std::move(file));
}

void Directory::removeFile(const std::string &fileName) {
    for (auto it = files.begin(); it != files.end(); ++it) {
        if ((*it)->getName() == fileName) {
            files.erase(it);
            return;
        }
    }
    throw std::runtime_error(Utilities::commandErrorMsg());
}

const std::vector<std::unique_ptr<File> > &Directory::getFiles() const {
    return files;
}
