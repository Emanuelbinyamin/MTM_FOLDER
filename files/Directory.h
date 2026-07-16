#pragma once
#include "File.h"

class Directory : public File {
public:
    virtual ~Directory() = default;

    std::unique_ptr<Action> CreateReadAction(const BasicRequest &request) const override;

    std::unique_ptr<Action> CreateSearchAction(const ContentRequest &request) const override;

    Directory(std::string name, Directory *parent);

private:
    std::vector<std::unique_ptr<File> > files;
};
