#pragma once
#include "Action.h"
#include <string>
#include <memory>
#include <utility>
#include <vector>
#include "Utilities.h"

// Forward declaration to resolve circular dependency.
// Using #include "Directory.h" here breaks the inheritance tree
// and causes unique_ptr conversion errors (incomplete type).
class Directory;

/*
Forward declarations of classes used in the request structs and File interface.
you need to include the actual headers in the .cpp files where you implement the methods.
feel free to add more forward declarations if you need them or change existing ones.
*/

// ─────────────────────────────────────────────────────────────────────────────
// Request structs
//
// Each command is described by a "request" that carries the data an Action
// needs to run. It is YOUR job to decide which fields each request needs
// (pointers to files, content, parent directory, flags, paths, ...).
//
// Tip: think about what information each Create*Action must hand to its Action.
// ─────────────────────────────────────────────────────────────────────────────

struct BasicRequest {
    // list delete and read
    std::string dirPath;
    std::string fileName;

    BasicRequest(std::string dirPath, std::string fileName)
        : dirPath(std::move(dirPath)), fileName(std::move(fileName)) {
    }

    ~BasicRequest() = default;
};

struct ContentRequest {
    // write and search
    std::string dirPath;
    std::string fileName;
    std::string content;

    ContentRequest(std::string dirPath, std::string fileName, std::string content)
        : dirPath(std::move(dirPath)), fileName(std::move(fileName)), content(std::move(content)) {
    }

    ~ContentRequest() = default;
};

struct CreateRequest {
    std::string type;
    std::string dirPath;
    std::string name;
    std::string targetPath;

    CreateRequest(std::string type, std::string dirPath, std::string name, std::string targetPath = "")
        : type(std::move(type)), dirPath(std::move(dirPath)), name(std::move(name)), targetPath(std::move(targetPath)) {
    }

    ~CreateRequest() = default;
};


// ─────────────────────────────────────────────────────────────────────────────
// File: the abstract component of the file-system tree.
//
// Every node in the tree (Directory, TextFile, SymbolicLink) is a File.
// Each concrete subtype is responsible for building the Action that performs
// a given operation on it (a "factory method" per operation).
//
// This is a pure interface: it is up to YOU to decide the data members and
// constructors of your concrete files.
// ─────────────────────────────────────────────────────────────────────────────
class File {
protected:
    std::string name;
    Directory *parent = nullptr;

    File(std::string name, Directory *parent) : name(std::move(name)), parent(parent) {
    }

public:
    virtual ~File() = default;

    std::string getName() const { return name; }

    Directory *getParent() const { return parent; }

    //only in Directory will be overrided, so all not Directory - gets false.
    virtual bool isDir() const { return false; }

    // Each concrete File builds the Action appropriate for its own type.
    virtual std::unique_ptr<Action> CreateReadAction(const BasicRequest &request) const = 0;

    virtual std::unique_ptr<Action> CreateDeleteAction(const BasicRequest &request) const = 0;

    virtual std::unique_ptr<Action> CreateListAction(const BasicRequest &request) const = 0;

    virtual std::unique_ptr<Action> CreateWriteAction(const ContentRequest &request) const = 0;

    virtual std::unique_ptr<Action> CreateSearchAction(const ContentRequest &request) const = 0;

    virtual std::unique_ptr<Action> CreateCreateAction(const CreateRequest &request) const = 0;
};
