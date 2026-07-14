#pragma once
#include "File.h"

class Directory : public File {
public:
    virtual ~Directory() = default;

    virtual std::unique_ptr<Action> CreateReadAction(ReadRequest& request) const override;
    virtual std::unique_ptr<Action> CreateSearchAction(SearchRequest& request) const override;

private:
    std::string path;
    std::vector<File> files;
};