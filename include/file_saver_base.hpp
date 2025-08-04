#ifndef TRANSLATOR_FILE_SAVER_BASE_HPP
#define TRANSLATOR_FILE_SAVER_BASE_HPP

#include "file_data_base.hpp"
#include <memory>
#include <string>

namespace Translator
{
    class FileSaverBase {
       public:
        FileSaverBase() {}

        virtual ~FileSaverBase() = default;

        // Method to save file data, to be implemented by derived classes
        virtual bool SaveFile(const std::string &translated_string, const std::string &path) = 0;
    };
}  // namespace Translator

#endif  // TRANSLATOR_FILE_SAVER_BASE_HPP