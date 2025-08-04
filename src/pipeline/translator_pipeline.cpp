#include "translator_pipeline.hpp"

#include <chrono>
#include <thread>

bool RunTranslatorPipeline(const string &file_path, const string &output_path,
                           const string &target_language,
                           const shared_ptr<FileLoaderBase> &file_loader_ptr,
                           const shared_ptr<DataProcessorBase> &data_processor_ptr,
                           const shared_ptr<MainTranslatorBase> &main_translator_ptr,
                           const shared_ptr<FileSaverBase> &file_saver_ptr) {
    // Load the file data using the file loader
    auto file_data = file_loader_ptr->LoadFile(file_path);
    if (!file_data) {
        return false;  // Failed to load file
    }

    data_processor_ptr->ProcessData(file_data);
    // Initialize the main translator
    main_translator_ptr->Initialize(target_language);

    while (data_processor_ptr->ProcessorStatus() == ProcessorStatus::PROCESSING) {
        auto processed_part = data_processor_ptr->GetProcessedDataPart();
        if (processed_part.empty()) break;  // 安全处理
        main_translator_ptr->TranslateString(processed_part);
    }

    if (data_processor_ptr->ProcessorStatus() == ProcessorStatus::FAILED) return false;

    // Get the translation result
    int wait_ms = 0;
    while (main_translator_ptr->GetStatus() == TranslatorsStatus::TRANSLATING && wait_ms < 30000) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        wait_ms += 200;
    }

    if (main_translator_ptr->GetStatus() != TranslatorsStatus::TRANSLATED) return false;

    string translationResult = main_translator_ptr->GetTranslationResult();

    // Save the translated result using the file saver
    if (!file_saver_ptr->SaveFile(translationResult, output_path)) {
        return false;  // Failed to save file
    }
    return true;
}