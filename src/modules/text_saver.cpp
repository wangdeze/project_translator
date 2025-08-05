#include "text_sever.hpp"

namespace Translator
{
    TextServer::TextServer() {}

    TextServer::~TextServer() = default;

    // Implementation of SaveFile method to save text data
    bool TextServer::SaveFile(const std::string &translated_string, const std::string &path) {
        // Here you would implement the logic to save the translated_string to the specified path
        // For now, we will just return true to indicate success
        return true;
    }
}  // namespace Translator