#include "FileSystem.h"
#include "Utilities.h"
#include "Action.h"
#include "File.h"

#include "HelpAction.h"
#include "CreateAction.h"
#include "DeleteAction.h"
#include "ReadAction.h"
#include "WriteAction.h"
#include "SearchAction.h"
#include "ListAction.h"
#include "HistoryAction.h"

#include "Directory.h"
#include "TextFile.h"
#include "SymbolicLink.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
#include <string>

// ── Singleton ────────────────────────────────────────────────────────────────

FileSystem::FileSystem() : root("/", nullptr) {
}

FileSystem &FileSystem::getInstance() {
    static FileSystem instance;
    return instance;
}

// not a method :
// get : string path, make it into a pointer to the target Directory
Directory *resolveDirectory(Directory *root, const std::string &path) {
    if (path == "/" || path.empty()) {
        return root;
    }

    // splits the path string
    std::vector<std::string> parts = Utilities::split(path);

    //iterates down from the root.
    Directory *current = root;
    for (const std::string &part: parts) {
        bool found = false;

        for (const auto &file: current->getFiles()) {
            if (file->getName() == part) {
                if (file->isDir()) {
                    // now we know it's a dir so static cast is legal
                    Directory *nextDir = static_cast<Directory *>(file.get());
                    current = nextDir;
                    found = true;
                    break;
                } else {
                    // we found a file with the same name, but he is not a dir
                    throw std::runtime_error(Utilities::FileNotFoundMsg());
                }
            }
        }
        if (!found) {
            throw std::runtime_error(Utilities::FileNotFoundMsg());
        }
    }
    return current;
}

File *FileSystem::getFileByAbsolutePath(const std::string &path) {
    if (path == "/" || path.empty()) {
        return &root;
    }

    // splits the path string
    std::vector<std::string> parts = Utilities::split(path);

    //iterates down from the root.
    Directory *current = &root;

    for (size_t i = 0; i < parts.size(); i++) {
        bool found = false;
        for (const auto &file: current->getFiles()) {
            if (file->getName() == parts[i]) {
                found = true;
                if (i == parts.size() - 1) {
                    return file.get();
                }
                if (file->isDir()) {
                    current = static_cast<Directory *>(file.get());
                    break;
                } else {
                    return nullptr;
                }
            }
        }
        if (!found) {
            return nullptr;
        }
    }
    return nullptr;
}

// ── Command handlers ─────────────────────────────────────────────────────────

std::unique_ptr<Action> FileSystem::handleHelp() {
    return std::make_unique<HelpAction>();
}

std::unique_ptr<Action> FileSystem::handleCreate(const std::string &type, const std::string &dirPath,
                                                 const std::string &name, const std::string &targetPath) {
    if (type != "directory" && type != "textfile" && type != "symlink") {
        throw std::runtime_error(Utilities::TypeErrorMsg());
    }
    Directory *dir = resolveDirectory(&root, dirPath);
    CreateRequest req(type, dirPath, name, targetPath);
    return dir->CreateCreateAction(req);
}

std::unique_ptr<Action> FileSystem::handleDelete(const std::string &dirPath, const std::string &name) {
    Directory *dir = resolveDirectory(&root, dirPath);
    BasicRequest req(dirPath, name);
    return dir->CreateDeleteAction(req);
}

std::unique_ptr<Action> FileSystem::handleRead(const std::string &dirPath, const std::string &name) {
    Directory *dir = resolveDirectory(&root, dirPath);

    for (const auto &file: dir->getFiles()) {
        if (file->getName() == name) {
            BasicRequest req(dirPath, name);
            return file->CreateReadAction(req);
        }
    }
    throw std::runtime_error(Utilities::FileNotFoundMsg());
}

std::unique_ptr<Action> FileSystem::handleWrite(const std::string &dirPath, const std::string &name,
                                                const std::string &content) {
    Directory *dir = resolveDirectory(&root, dirPath);

    for (const auto &file: dir->getFiles()) {
        if (file->getName() == name) {
            ContentRequest req(dirPath, name, content);
            return file->CreateWriteAction(req);
        }
    }
    throw std::runtime_error(Utilities::FileNotFoundMsg());
}

std::unique_ptr<Action> FileSystem::handleSearch(const std::string &dirPath, const std::string &name,
                                                 const std::string &word) {
    Directory *dir = resolveDirectory(&root, dirPath);

    for (const auto &file: dir->getFiles()) {
        if (file->getName() == name) {
            ContentRequest req(dirPath, name, word);
            return file->CreateSearchAction(req);
        }
    }
    throw std::runtime_error(Utilities::FileNotFoundMsg());
}

// std::unique_ptr<Action> FileSystem::handleList(const std::string &dirPath) {
//     Directory *dir = resolveDirectory(&root, dirPath);
//     BasicRequest req(dirPath, "");
//     return dir->CreateListAction(req);
// }
std::unique_ptr<Action> FileSystem::handleList(const std::string &dirPath) {
    File *target = getFileByAbsolutePath(dirPath);
    if (!target) {
        throw std::runtime_error(Utilities::FileNotFoundMsg());
    }
    BasicRequest req(dirPath, "");
    return target->CreateListAction(req);
}

std::unique_ptr<Action> FileSystem::handleHistory() {
    return std::make_unique<HistoryAction>();
}

// ── Main CLI loop ─────────────────────────────────────────────────────────────

void FileSystem::run() {
    std::string line;
    while (true) {
        Utilities::printPrompt();
        if (!std::getline(std::cin, line))
            break;

        auto args = Utilities::parseCommand(line);
        if (args.empty())
            continue;

        const std::string &cmd = args[0];

        try {
            std::unique_ptr<Action> action;

            if (cmd == "exit") {
                break;
            } else if (cmd == "help") {
                action = handleHelp();
            } else if (cmd == "create") {
                if (args.size() < 4) throw std::runtime_error(Utilities::commandErrorMsg());
                if (args[1] == "symlink" && args.size() != 5) throw std::runtime_error(Utilities::commandErrorMsg());
                if (args[1] != "symlink" && args.size() != 4) throw std::runtime_error(Utilities::commandErrorMsg());
                std::string targetPath = (args.size() == 5) ? args[4] : ""; // for symLink
                action = handleCreate(args[1], args[2], args[3], targetPath);
            } else if (cmd == "delete") {
                if (args.size() != 3) throw std::runtime_error(Utilities::commandErrorMsg());
                action = handleDelete(args[1], args[2]);
            } else if (cmd == "list") {
                if (args.size() != 2) throw std::runtime_error(Utilities::commandErrorMsg());
                action = handleList(args[1]);
            } else if (cmd == "read") {
                if (args.size() != 3) throw std::runtime_error(Utilities::commandErrorMsg());
                action = handleRead(args[1], args[2]);
            } else if (cmd == "write") {
                if (args.size() < 4) throw std::runtime_error(Utilities::commandErrorMsg());
                std::string content = Utilities::joinArgs(args.begin() + 3, args.end());
                action = handleWrite(args[1], args[2], content);
            } else if (cmd == "search") {
                if (args.size() < 4) throw std::runtime_error(Utilities::commandErrorMsg());
                std::string word = Utilities::joinArgs(args.begin() + 3, args.end());
                action = handleSearch(args[1], args[2], word);
            } else if (cmd == "history") {
                action = handleHistory();
            } else {
                throw std::runtime_error(Utilities::commandErrorMsg());
            }
            if (action && cmd != "exit") {
                action->setCommandLine(cmd);

                action->execute();
                Utilities::printActionExecuted(cmd);

                if (cmd != "help" && cmd != "history") {
                    history.push_back(std::move(action));
                }
            }
        } catch (const std::exception &e) {
            Utilities::printError(e.what());
        }
    }
}
