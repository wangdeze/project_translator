#pragma once

#include "common/log.hpp"
#include "data_processor_base.hpp"
#include "file_data_base.hpp"
#include "file_loader_base.hpp"
#include "file_saver_base.hpp"
#include "main_translator_base.hpp"

using namespace Translator;
using namespace std;

bool RunTranslatorPipeline(const string &file_path, const string &output_path,
                           const string &target_language,
                           const shared_ptr<FileLoaderBase> &file_loader_ptr,
                           const shared_ptr<DataProcessorBase> &data_processor_ptr,
                           const shared_ptr<MainTranslatorBase> &main_translator_ptr,
                           const shared_ptr<FileSaverBase> &file_saver_ptr);