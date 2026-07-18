#pragma once
#include "File.h"
#include "ListAction.h"
#include "DeleteAction.h"
#include "CreateAction.h"
#include "SearchAction.h"
#include "ReadAction.h"

class Directory : public File {
public:
    ~Directory() override = default;

    Directory(const std::string &name, Directory *parent);

    std::unique_ptr<Action> CreateReadAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateWriteAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateSearchAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateDeleteAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateListAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateCreateAction(const CreateRequest &request) const override;

    void addFile(std::unique_ptr<File> file);

    void removeFile(const std::string &fileName);

    bool isDir() const override { return true; }

    bool isSymLink() const override { return false; }

    const std::vector<std::unique_ptr<File> > &getFiles() const;

private:
    std::vector<std::unique_ptr<File> > files;
};
