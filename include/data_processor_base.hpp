#ifndef TRANSLATOR_DATA_PROCESSOR_BASE_HPP
#define TRANSLATOR_DATA_PROCESSOR_BASE_HPP

#include <memory>
#include <string>
#include "file_data_base.hpp"

namespace Translator
{
    // Define an enum for processor status
    enum class ProcessorStatus
    {
        NOT_STARTED,
        PROCESSING,
        PROCESSED,
        FAILED
    };

    // Base class for data processing
    class DataProcessorBase
    {
    public:
        DataProcessorBase() {}
        virtual ~DataProcessorBase() = default;

        // Method to process data, to be implemented by derived classes
        virtual bool ProcessData(const std::shared_ptr<FileDataBase> &data) = 0;

        // Method to get a part of the processed data, to be implemented by derived classes
        virtual std::string GetProcessedDataPart() const = 0;

        // Method to get the processor status, to be implemented by derived classes
        virtual ProcessorStatus ProcessorStatus() const = 0;
    };
} // namespace Translator

#endif // TRANSLATOR_DATA_PROCESSOR_BASE_HPP