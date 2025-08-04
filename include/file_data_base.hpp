#ifndef TRANSLATOR_FILE_DATA_BASE_HPP
#define TRANSLATOR_FILE_DATA_BASE_HPP
namespace Translator
{
    // Define an enum for file types
    enum FileType {
        VIDEO = 1,
        AUDIO = 2,
        TEXT = 3
    };

    // Base class for file data
    class FileDataBase
    {
    private:
        /* data */
    public:
        FileDataBase() {}
        virtual ~FileDataBase() = default;
        virtual int GetFileType() const = 0;
    };
} // namespace Translator
#endif // TRANSLATOR_FILE_DATA_BASE_HPP