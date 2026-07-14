#pragma once
#include "File.h"

class Directory : public File {
public:
    virtual ~Directory() = default;

    std::unique_ptr<Action> CreateReadAction(const BasicRequest& request) const override;
    std::unique_ptr<Action> CreateSearchAction(const ContentRequest& request) const override;

private:
    std::string path;
    std::vector<File> files;
};