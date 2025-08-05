#ifndef TrANSLATOR_MAIN_TRANSLATOR_BASE_HPP
#define TRANSLATOR_MAIN_TRANSLATOR_BASE_HPP

#pragma once

#include "file_data_base.hpp"
#include <memory>
#include <string>
#include <vector>

namespace Translator
{
    enum TranslatorsStatus {
        NOT_STARTED,
        INITIALIZING,
        INITIALIZED,
        TRANSLATING,
        TRANSLATED,
        FAILED
    };

    class MainTranslatorBase {
    public:
        MainTranslatorBase() {}

        virtual ~MainTranslatorBase() = default;

        // Method to initialize the translator, to be implemented by derived classes
        virtual void Initialize() = 0;
        virtual void Initialize(const std::string &target_language) = 0;

        // Method to translate input Data, to be implemented by derived classes
        virtual bool TranslateData(const std::shared_ptr<FileDataBase> &file_data) = 0;

        virtual void TranslateString(const std::string &origin_string) = 0;

        virtual TranslatorsStatus GetStatus() = 0;

        // Method to get the translation result, to be implemented by derived classes
        virtual std::string GetTranslationResult() const = 0;

        virtual std::vector<std::string> GetTranslationResultInLine() const = 0;
    };
}  // namespace Translator

#endif  // TRANSLATOR_MAIN_TRANSLATOR_BASE_HPP