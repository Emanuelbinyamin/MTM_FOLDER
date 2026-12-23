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

    // Create factory methods overrided from file.h according to the request's logic
    std::unique_ptr<Action> CreateReadAction(const BasicRequest &request) const override;

    // directory doesn't support writing - throws type error message
    std::unique_ptr<Action> CreateWriteAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateSearchAction(const ContentRequest &request) const override;

    std::unique_ptr<Action> CreateDeleteAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateListAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateCreateAction(const CreateRequest &request) const override;

    // method receives a file and adds it to the directory
    void addFile(std::unique_ptr<File> file);

    // method receives a file nane and removes the file from the directory if it exists
    void removeFile(const std::string &fileName);

    // methods for file type assurance returns if file is directory or symlink otherwise a text file
    bool isDir() const override { return true; }

    bool isSymLink() const override { return false; }

    // the method returns all the files the directory contains
    const std::vector<std::unique_ptr<File> > &getFiles() const;

private:
    // all directory files
    std::vector<std::unique_ptr<File> > files;
};
