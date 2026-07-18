#pragma once
#include "File.h"

class SymbolicLink : public File {
private :
    std::string targetPath;

    File *getTarget() const;

public:
    SymbolicLink(const std::string &name, Directory *parent, const std::string &targetPath);

    ~SymbolicLink() override = default;

    bool isDir() const override { return false; }

    bool isSymLink() const override { return true; }

    std::unique_ptr<Action> CreateReadAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateWriteAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateSearchAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateDeleteAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateListAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateCreateAction(const CreateRequest &request) const override;
};
