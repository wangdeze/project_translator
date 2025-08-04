#ifndef TRANSLATOR_VIDEO_DATA_HPP
#define TRANSLATOR_VIDEO_DATA_HPP
#include "stdio.h"
#include "file_data_base.hpp"

namespace Translator
{
    class VideoData : public FileDataBase
    {
    private:
        int file_type = VIDEO; // Assuming VIDEO is defined in FileType enum
    public:
        VideoData() {}
        ~VideoData() override = default;

        int GetFileType() const override {
            printf("Getting video file type\n");
            return file_type; // Example file type for video
        }
    };
} // namespace Translator
#endif