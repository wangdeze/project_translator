cmake_minimum_required(VERSION 3.10)
project(TranslatorPipelineDemo)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src/modules
)

# 模块源文件分组
file(GLOB_RECURSE LOADER_SRC    
    src/modules/video/*.cpp
    src/modules/video/*.hpp
)
file(GLOB_RECURSE PROCESSOR_SRC 
    src/modules/video2text/*.cpp
    src/modules/video2text/*.hpp
)
file(GLOB_RECURSE TRANSLATOR_SRC 
    src/modules/translator/*.cpp
    src/modules/translator/*.hpp
)
file(GLOB_RECURSE SAVER_SRC
    src/modules/text_saver.hpp
    src/modules/text_saver.cpp
)

# 构建每个模块为静态库
add_library(loader     STATIC ${LOADER_SRC})
add_library(processor  STATIC ${PROCESSOR_SRC})
add_library(translator STATIC ${TRANSLATOR_SRC})
add_library(saver      STATIC ${SAVER_SRC})

# 主程序源文件
file(GLOB_RECURSE MAIN_SRC 
    src/main.cpp 
    src/interface/*.cpp 
    src/pipeline/*.cpp
)

# 主可执行程序
add_executable(my_translator ${MAIN_SRC})

# 链接模块
target_link_libraries(my_translator
    PRIVATE
    loader
    processor
    translator
    saver
)