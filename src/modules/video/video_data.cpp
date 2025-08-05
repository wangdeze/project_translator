#include "video_data.hpp"

namespace Translator
{
    VideoData::VideoData() {}

    VideoData::~VideoData() = default;

    int VideoData::GetFileType() const {
        printf("Getting video file type\n");
        return file_type;  // Example file type for video
    }
}  // namespace Translator