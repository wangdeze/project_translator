#ifndef TRANSLATOR_TEXT_TRANSLATOR_HPP
#define TRANSLATOR_TEXT_TRANSLATOR_HPP

#include "main_translator_base.hpp"
#include "thread_pool.hpp"
#include <memory>
#include <string>
#include <thread>

namespace Translator
{
    class TextTranslator : public MainTranslatorBase {
       private:
        std::string target_language_;
        TranslatorsStatus status_;
        std::string translation_result_;
        std::unique_ptr<ThreadPool> thread_pool_ptr_;

        void translateText(const std::string &text) {
            // Here you would implement the logic to translate text
            // For now, we will just simulate translation by appending the target
            // language
            translation_result_ += "Translated to " + target_language_ + ": " + text + "\n";
        }

       public:
        TextTranslator() : status_(TranslatorsStatus::NOT_STARTED) {
            thread_pool_ptr_ = std::make_unique<ThreadPool>(std::thread::hardware_concurrency());
            status_ = TranslatorsStatus::INITIALIZING;
        }

        ~TextTranslator() override = default;

        void Initialize(const std::string &target_language) override {
            target_language_ = target_language;
            status_ = TranslatorsStatus::INITIALIZED;
        }

        void TranslateString(const std::string &text) override {
            // Simulate translation process
            if (status_ == TranslatorsStatus::INITIALIZED) {
                // Here you would implement the actual translation logic
                translation_result_ += "Translated text to " + target_language_ + ": " + text;
                status_ = TranslatorsStatus::TRANSLATED;
            }
            else {
                status_ = TranslatorsStatus::FAILED;
            }
        }

        TranslatorsStatus GetStatus() const override { return status_; }

        std::string GetTranslationResult() const override { return translation_result_; }

        void Initialize() override {
            // 默认调用有参版本（也可以设置为默认语言）
            Initialize("en");
        }

        bool TranslateData(const std::shared_ptr<FileDataBase> &file_data) override {
            // 你可以实现 file_data 到 string 的转换后翻译
            return false;  // 暂不支持这种方式
        }
    };
}  // namespace Translator

#endif  // TRANSLATOR_TEXT_TRANSLATOR_HPP