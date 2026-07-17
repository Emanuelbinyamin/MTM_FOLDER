#include "FileSystem.h"
#include "Utilities.h"
#include "Action.h"
#include "File.h"

#include "HelpAction.h"
#include "ExitAction.h"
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

// ── Command handlers ─────────────────────────────────────────────────────────

// TODO: Each one should validate its
//       arguments, locate the relevant file/directory, build the matching
//       request, and return the Action produced by the file's Create*Action.

std::unique_ptr<Action> FileSystem::handleHelp() {
    return std::make_unique<HelpAction>();
}

std::unique_ptr<Action> FileSystem::handleCreate(const std::string &type, const std::string &dirPath,
                                                 const std::string &name) {
    return std::make_unique<CreateAction>();
    // בעתיד: כאן תעביר את המשתנים לתוך CreateRequest
}

std::unique_ptr<Action> FileSystem::handleDelete(const std::string &dirPath, const std::string &name) {
    return std::make_unique<DeleteAction>();
}

std::unique_ptr<Action> FileSystem::handleRead(const std::string &dirPath, const std::string &name) {
    return std::make_unique<ReadAction>();
}

std::unique_ptr<Action> FileSystem::handleWrite(const std::string &dirPath, const std::string &name,
                                                const std::string &content) {
    return std::make_unique<WriteAction>();
}

std::unique_ptr<Action> FileSystem::handleSearch(const std::string &dirPath, const std::string &name,
                                                 const std::string &word) {
    return std::make_unique<SearchAction>();
}

std::unique_ptr<Action> FileSystem::handleList(const std::string &dirPath) {
    return std::make_unique<ListAction>();
}

std::unique_ptr<Action> FileSystem::handleHistory() {
    return std::make_unique<HistoryAction>();
}

std::unique_ptr<Action> FileSystem::handleExit() {
    return std::make_unique<ExitAction>();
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
                action = handleCreate(args[1], args[2], args[3]);
            } else if (cmd == "delete") {
                if (args.size() < 3) throw std::runtime_error(Utilities::commandErrorMsg());
                action = handleDelete(args[1], args[2]);
            } else if (cmd == "list") {
                if (args.size() < 2) throw std::runtime_error(Utilities::commandErrorMsg());
                action = handleList(args[1]);
            } else if (cmd == "read") {
                if (args.size() < 3) throw std::runtime_error(Utilities::commandErrorMsg());
                action = handleRead(args[1], args[2]);
            } else if (cmd == "write") {
                if (args.size() < 4) throw std::runtime_error(Utilities::commandErrorMsg());

                std::string content = "";
                for (size_t i = 3; i < args.size(); ++i) {
                    content += args[i];
                    if (i < args.size() - 1) {
                        content += " ";
                    }
                }
                action = handleWrite(args[1], args[2], content);
            } else if (cmd == "search") {
                if (args.size() < 4) throw std::runtime_error(Utilities::commandErrorMsg());
                action = handleSearch(args[1], args[2], args[3]);
            } else if (cmd == "history") {
                action = handleHistory();
            } else {
                throw std::runtime_error(Utilities::commandErrorMsg());
            }
            if (action && cmd != "exit") {
                action->setCommandLine(line);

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
