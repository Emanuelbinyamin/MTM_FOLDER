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

public:
    ~FileSystem() = default;

    // the root Directory "/" (it has no parent)
    Directory root;

    // the method receives absolute path of a file, and returns the file itself
    File* getFileByAbsolutePath(const std::string& path);

    // Singleton instance getter
    static FileSystem &getInstance();

    std::vector<std::unique_ptr<Action> > history;

    void run(); // interactive shell
};

// not a method :
// get : string path, make it into a pointer to the target Directory
Directory *resolveDirectory(Directory *root, const std::string &path);
