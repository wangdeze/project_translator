#include "translator_interface.hpp"
#include <iostream>
#include <memory>

int main() {
    printf("Hello Project Translator\n");
    std::string input_path = "path/to/video/file.mp4";
    std::string output_path = "path/to/output/file.txt";
    if (Translate2English(input_path, output_path)) {
        std::cout << "Translation completed successfully!" << std::endl;
    }
    else {
        std::cerr << "Translation failed." << std::endl;
    }
    return 0;
}