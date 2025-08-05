#include "video2text.hpp"

namespace Translator
{
    Video2TextProcessor::Video2TextProcessor() {
        status_ = ProcessorStatus::NOT_STARTED;  // Set initial status
    }

    Video2TextProcessor::~Video2TextProcessor() = default;

    bool Video2TextProcessor::ProcessData(const std::shared_ptr<FileDataBase> &data) {
        // Here you would implement the logic to convert video data to text
        // For now, we will just return a dummy FileDataBase object
        printf("Processing video data to text\n");
        status_ = ProcessorStatus::PROCESSING;
        processVideoData(data);
        return true;  // Replace with actual text data processing
    }

    std::string Video2TextProcessor::GetProcessedDataPart() {
        if (!processed_text_.empty()) {
            std::string part = std::move(processed_text_.front());
            processed_text_.pop();
            UpdateStatus();
            return part;
        }
        return "";
    }

    Translator::ProcessorStatus Video2TextProcessor::ProcessorStatus() {
        // Here you would implement the logic to determine the processor status
        // For now, we will return PROCESSING as a placeholder
        UpdateStatus();
        return status_;  // Replace with actual status logic
    }

    void Video2TextProcessor::processVideoData(const std::shared_ptr<FileDataBase> &data) {
        // Here you would implement the logic to convert video data to text
        // For now, we will just simulate processing by adding dummy text
        while (count_down_ > 0) {
            processed_text_.push("Processed text from video data " + std::to_string(count_down_));
            count_down_--;
        }
    }

    void Video2TextProcessor::UpdateStatus() {
        status_ =
            processed_text_.empty() ? ProcessorStatus::PROCESSED : ProcessorStatus::PROCESSING;
    }
}  // namespace Translator