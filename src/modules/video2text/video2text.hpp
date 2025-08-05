#ifndef TRANSLATOR_VIDEO2TEXT_HPP
#define TRANSLATOR_VIDEO2TEXT_HPP

#include "data_processor_base.hpp"
#include <queue>

namespace Translator
{
    class Video2TextProcessor : public DataProcessorBase {
    private:
        // You can add member variables here if needed, e.g., for storing processed
        // text
        std::queue<std::string> processed_text_;
        Translator::ProcessorStatus status_ = ProcessorStatus::NOT_STARTED;

        // test func
        int count_down_{100};

        void processVideoData(const std::shared_ptr<FileDataBase> &data);

        void UpdateStatus();

    public:
        Video2TextProcessor();

        ~Video2TextProcessor() override;

        bool ProcessData(const std::shared_ptr<FileDataBase> &data) override;

        std::string GetProcessedDataPart() override;

        Translator::ProcessorStatus ProcessorStatus() override;
    };
}  // namespace Translator

#endif  // TRANSLATOR_VIDEO2TEXT_HPP