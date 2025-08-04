#ifndef TRANSLATOR_VIDEO_LOADER_HPP
#define TRANSLATOR_VIDEO_LOADER_HPP
#include <string>
#include "video_data.hpp"
#include "file_loader_base.hpp"

namespace Translator
{
    class VideoLoader : public FileLoaderBase
    {
    public:
        VideoLoader() {}
        ~VideoLoader() override = default;

        std::shared_ptr<FileDataBase> LoadFile(const std::string &path) override;
    };
} // namespace Translator
#endif // TRANSLATOR_VIDEO_LOADER_HPP