#pragma once
#include "File.h"
#include <string>
#include <vector>
#include <memory>

#include "Directory.h"

// ─────────────────────────────────────────────────────────────────────────────
// TextFile — a WORKED EXAMPLE of a concrete File (a leaf in the tree).
//
// This header is given to you as a reference so you can see how a concrete File
// looks: it stores its own data, implements getName/getParent, and builds the
// Actions for the operations it supports.
//
// Use this as a model to design your own Directory and SymbolicLink classes.
// You still have to implement TextFile's methods in TextFile.cpp.
// ─────────────────────────────────────────────────────────────────────────────
class TextFile : public File {
public:
    TextFile(const std::string &name, Directory *parent);

    ~TextFile() override = default;

    // methods for file type assurance returns if file is directory or symlink otherwise a text file
    bool isDir() const override { return false; }

    bool isSymLink() const override { return false; }

    // Create factory methods overrided from file.h according to the request's logic

    std::unique_ptr<Action> CreateReadAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateWriteAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateSearchAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateDeleteAction(const BasicRequest &request) const override;

    // text file doesn't support those actions - throws type error message
    std::unique_ptr<Action> CreateListAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateCreateAction(const CreateRequest &request) const override;

    // TextFile-specific content API
    virtual void WriteContent(const std::string &content); // append one line
    virtual const std::vector<std::string> &ReadContent() const; // all lines


private:
    // text file content
    std::vector<std::string> lines;
};
