#include "translator_interface.hpp"
#include "translator_pipeline.hpp"
#include "../modules/video/video_loader.hpp"
#include "../modules/video/video_data.hpp"
#include "../modules/video2text/video2text.hpp"
#include "../modules/translator/text_translator.hpp"
#include "../modules/text_sever.hpp"
#include <memory>

bool Translate2English(const std::string& input_path, const std::string& output_path) {
    return RunTranslatorPipeline(
        input_path, output_path, "en",
        std::make_shared<Translator::VideoLoader>(),
        std::make_shared<Translator::Video2TextProcessor>(),
        std::make_shared<Translator::TextTranslator>(),
        std::make_shared<Translator::TextServer>()
    );
}