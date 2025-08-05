#include "text_translator.hpp"

namespace Translator
{
    TextTranslator::TextTranslator() : status_(TranslatorsStatus::NOT_STARTED) {
        thread_pool_ptr_ = std::make_unique<ThreadPool>(std::thread::hardware_concurrency());
        status_ = TranslatorsStatus::INITIALIZING;
    }

    void TextTranslator::Initialize(const std::string &target_language) {
        target_language_ = target_language;
        status_ = TranslatorsStatus::INITIALIZED;
    }

    void TextTranslator::Initialize() {
        // 默认调用有参版本（也可以设置为默认语言）
        Initialize("en");
    }

    void TextTranslator::TranslateString(const std::string &text) {
        if (status_ == TranslatorsStatus::INITIALIZED) {
            // throw std::runtime_error("Translator initialized");
            translation_result_in_line_.clear();
            status_ = TranslatorsStatus::TRANSLATING;
            translation_count_ = 0;
        }

        // 使用线程池异步翻译文本
        auto future = thread_pool_ptr_->enqueue(&TextTranslator::translateText, this, text);
        translation_count_++;
        translated_map_[translation_count_] = std::move(future);
    }

    bool TextTranslator::TranslateData(const std::shared_ptr<FileDataBase> &file_data) {
        // 你可以实现 file_data 到 string 的转换后翻译
        return false;  // 暂不支持这种方式
    }

    std::string TextTranslator::translateText(const std::string &text) {
        // Here you would implement the logic to translate text
        // For now, we will just simulate translation by appending the target
        // language
        return "Translated to " + target_language_ + ": " + text + "\n";
    }

    TranslatorsStatus TextTranslator::UpdateStatus() {
        if (status_ == TranslatorsStatus::TRANSLATING) {
            if (thread_pool_ptr_->allDone()) {
                if (translated_map_.size() == translation_count_) {
                    status_ = TranslatorsStatus::TRANSLATED;
                    translation_result_in_line_.clear();
                    for (auto &[id, ful] : translated_map_) {
                        try {
                            translation_result_in_line_.push_back(std::move(ful.get()));
                        }
                        catch (const std::exception &e) {
                            status_ = TranslatorsStatus::FAILED;
                            return status_;
                        }
                    }
                }
                else {
                    status_ = TranslatorsStatus::FAILED;
                }
            }
        }
        return status_;
    }

}  // namespace Translator