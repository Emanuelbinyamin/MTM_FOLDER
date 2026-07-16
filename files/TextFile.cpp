#include "TextFile.h"

void TextFile::WriteContent(const std::string &content) {

}
std::unique_ptr<Action> TextFile::CreateListAction(const BasicRequest& request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}

std::unique_ptr<Action> TextFile::CreateCreateAction(const CreateRequest& request) const {
    throw std::runtime_error(Utilities::commandErrorMsg());
}