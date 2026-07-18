#include "TextFile.h"

#include "ReadAction.h"
#include "WriteAction.h"
#include "DeleteAction.h"
#include "SearchAction.h"

TextFile::TextFile(const std::string &name, Directory *parent) : File(name, parent) {
}

void TextFile::WriteContent(const std::string &content) {
    lines.push_back(content);
}

const std::vector<std::string> &TextFile::ReadContent() const {
    return lines;
}

bool TextFile::isDir() const {
    return false;
}

std::unique_ptr<Action> TextFile::CreateListAction(const BasicRequest &request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}

std::unique_ptr<Action> TextFile::CreateCreateAction(const CreateRequest &request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}

std::unique_ptr<Action> TextFile::CreateDeleteAction(const BasicRequest &request) const {
    return std::make_unique<DeleteAction>(parent, request.fileName);
}

std::unique_ptr<Action> TextFile::CreateReadAction(const BasicRequest &request) const {
    return std::make_unique<ReadAction>(const_cast<TextFile*>(this));
}

std::unique_ptr<Action> TextFile::CreateSearchAction(const ContentRequest &request) const {
    return std::make_unique<SearchAction>(const_cast<TextFile*>(this), request.content);
}

std::unique_ptr<Action> TextFile::CreateWriteAction(const ContentRequest &request) const {
    return std::make_unique<WriteAction>(const_cast<TextFile*>(this), request.content);
}
