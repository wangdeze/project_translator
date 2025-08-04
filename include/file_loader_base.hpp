#ifndef TRANSLATOR_FILE_LOADER_BASE_HPP
#define TRANSLATOR_FILE_LOADER_BASE_HPP

#include "file_data_base.hpp"
#include <memory>
#include <string>

namespace Translator
{
    class FileLoaderBase {
       private:
        /* data */
       public:
        FileLoaderBase() {}

        virtual ~FileLoaderBase() = default;

        virtual std::shared_ptr<FileDataBase> LoadFile(const std::string &path) = 0;
    };

}  // namespace Translator
#endif  // TRANSLATOR_FILE_LOADER_BASE_HPP