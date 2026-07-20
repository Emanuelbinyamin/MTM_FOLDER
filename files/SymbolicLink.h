#pragma once
#include "File.h"

class SymbolicLink : public File {
private :
    // the path of the file the symlink is pointing
    std::string targetPath;

    // method for getting the target file from its path
    File *getTarget() const;

public:
    SymbolicLink(const std::string &name, Directory *parent, const std::string &targetPath);

    ~SymbolicLink() override = default;

    // methods for file type assurance returns if file is directory or symlink otherwise a text file
    bool isDir() const override { return false; }

    bool isSymLink() const override { return true; }

    // Create factory methods overrided from file.h moving it forward for the target text file the link is pointing on

    std::unique_ptr<Action> CreateReadAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateWriteAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateSearchAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateDeleteAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateListAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateCreateAction(const CreateRequest &request) const override;
};
