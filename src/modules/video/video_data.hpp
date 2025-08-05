#ifndef TRANSLATOR_VIDEO_DATA_HPP
#define TRANSLATOR_VIDEO_DATA_HPP
#include "file_data_base.hpp"
#include "stdio.h"

namespace Translator
{
    class VideoData : public FileDataBase {
    private:
        int file_type = VIDEO;  // Assuming VIDEO is defined in FileType enum
    public:
        VideoData();

        ~VideoData() override;

        int GetFileType() const override;
    };
}  // namespace Translator
#endif