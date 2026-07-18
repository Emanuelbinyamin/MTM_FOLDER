#pragma once
#include "Action.h"
#include "File.h"
#include <memory>
#include <string>
#include <vector>
#include "Directory.h"

// ─────────────────────────────────────────────────────────────────────────────
// FileSystem — the Singleton front-end for the whole virtual FS.
//
// It owns the root directory, parses each command line, builds the right Action
// and executes it. Only `help` and `exit` are wired for you; the rest of the
// commands (create, list, read, write, delete, search, import, export, history)
// are YOUR job.
// ─────────────────────────────────────────────────────────────────────────────
class FileSystem {
    // Singleton - private constructor
    FileSystem();

    // Delete copy constructor and assignment operator
    FileSystem(const FileSystem &) = delete;

    FileSystem &operator=(const FileSystem &) = delete;

    // ── Command handlers ─────────────────────────────────────────────────────
    std::unique_ptr<Action> handleHelp();

    std::unique_ptr<Action> handleCreate(const std::string &type, const std::string &dirPath, const std::string &name, const std::string &targetPath);

    std::unique_ptr<Action> handleDelete(const std::string &dirPath, const std::string &name);

    std::unique_ptr<Action> handleRead(const std::string &dirPath, const std::string &name);

    std::unique_ptr<Action> handleWrite(const std::string &dirPath, const std::string &name,
                                        const std::string &content);

    std::unique_ptr<Action> handleSearch(const std::string &dirPath, const std::string &name, const std::string &word);

    std::unique_ptr<Action> handleList(const std::string &dirPath);

    std::unique_ptr<Action> handleHistory();

    std::unique_ptr<Action> handleExit();

public:
    ~FileSystem() = default;

    // the root Directory "/" (it has no parent)
    Directory root;

    File* getFileByAbsolutePath(const std::string& path);

    // Singleton instance getter
    static FileSystem &getInstance();

    std::vector<std::unique_ptr<Action> > history;

    void run(); // interactive shell
};

Directory *resolveDirectory(Directory *root, const std::string &path);
