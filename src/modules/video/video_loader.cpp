#include "video_loader.hpp"

namespace Translator
{
    VideoLoader::VideoLoader() {}

    VideoLoader::~VideoLoader() = default;

    std::shared_ptr<FileDataBase> VideoLoader::LoadFile(const std::string &file_path) {
        // Here you would implement the logic to load video data from the file
        // For now, we will just simulate loading by creating a dummy FileDataBase
        // object
        printf("Loading video file: %s\n", file_path.c_str());
        return std::make_shared<VideoData>();
    }
}  // namespace Translator