#ifndef TRANSLATOR_TEXT_TRANSLATOR_HPP
#define TRANSLATOR_TEXT_TRANSLATOR_HPP

#include "common/thread_pool.hpp"
#include "main_translator_base.hpp"
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace Translator
{
    class TextTranslator : public MainTranslatorBase {
    private:
        std::string target_language_;
        TranslatorsStatus status_;
        std::vector<std::string> translation_result_in_line_;

        std::unique_ptr<ThreadPool> thread_pool_ptr_;
        std::map<int, std::future<std::string>> translated_map_;
        int64_t translation_count_{0};

        std::string translateText(const std::string &text);
        TranslatorsStatus UpdateStatus();

    public:
        TextTranslator();

        ~TextTranslator() override = default;

        void Initialize(const std::string &target_language) override;

        void Initialize() override;

        void TranslateString(const std::string &text) override;

        TranslatorsStatus GetStatus() override {
            UpdateStatus();
            return status_;
        }

        std::string GetTranslationResult() const override { return ""; }

        std::vector<std::string> GetTranslationResultInLine() const override {
            return translation_result_in_line_;
        }

        bool TranslateData(const std::shared_ptr<FileDataBase> &file_data) override;
    };
}  // namespace Translator

#endif  // TRANSLATOR_TEXT_TRANSLATOR_HPP