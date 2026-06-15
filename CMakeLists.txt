cmake_minimum_required(VERSION 3.15)
project(PersonalRepository LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 如果没有在命令行指定构建类型，默认设为 Debug
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 针对不同的构建类型设置不同的编译选项
# Debug 模式下：开启调试信息(-g) 且 不优化(-O0)
set(CMAKE_C_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

# Release 模式下：开启最高级别优化(-O3)
set(CMAKE_C_FLAGS_RELEASE "-O3")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")
# common_tools 静态库
# file(GLOB_RECURSE COMMON_TOOLS_SOURCES "common_tools/*.cpp")
set(COMMON_TOOLS_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/common_tools/timer/timer.cpp)
if(COMMON_TOOLS_SOURCES)
    add_library(common_tools STATIC ${COMMON_TOOLS_SOURCES})
    target_include_directories(common_tools PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
endif()

set(ALGORITHM_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/algorithm/dailyPractise.h)
if(ALGORITHM_SOURCES)
    add_library(algorithm INTERFACE ${ALGORITHM_SOURCES})
    target_include_directories(algorithm INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
endif()

# unitTest 可执行文件
set(UNIT_TEST_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/unitTest/main.cpp)
if(UNIT_TEST_SOURCES)
    add_executable(unitTest ${UNIT_TEST_SOURCES})
    target_link_libraries(unitTest PRIVATE common_tools)
endif()


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)