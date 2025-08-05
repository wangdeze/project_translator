#ifndef TRANSLATOR_TEXT_SERVER_HPP
#define TRANSLATOR_TEXT_SERVER_HPP

#include "file_saver_base.hpp"

namespace Translator
{
    class TextServer : public FileSaverBase {
    public:
        TextServer();

        ~TextServer() override;

        // Implementation of SaveFile method to save text data
        bool SaveFile(const std::string &translated_string, const std::string &path) override;
    };
}  // namespace Translator

#endif  // TRANSLATOR_TEXT_SERVER_HPP