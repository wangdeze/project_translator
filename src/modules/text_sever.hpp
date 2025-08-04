#ifndef TRANSLATOR_TEXT_SERVER_HPP
#define TRANSLATOR_TEXT_SERVER_HPP

#include "file_saver_base.hpp"

namespace Translator
{
    class TextServer : public FileSaverBase {
       public:
        TextServer() {}

        ~TextServer() override = default;

        // Implementation of SaveFile method to save text data
        bool SaveFile(const std::string &translated_string, const std::string &path) override {
            // Here you would implement the logic to save the translated_string to the
            // specified path For now, we will just return true to indicate success
            return true;
        }
    };
}  // namespace Translator

#endif  // TRANSLATOR_TEXT_SERVER_HPP