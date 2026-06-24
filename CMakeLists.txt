cmake_minimum_required(VERSION 3.10)
project(sound_processor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    waveform/waveform.cpp
    waveform/wav_io.cpp
    filters/ampl_filter.cpp
    filters/normalize_filter.cpp
    filters/silence_filter.cpp
    filters/timestretch_filter.cpp
    filters/lowpass_filter.cpp
    filters/generator_sin_filter.cpp
    filters/generator_am_filter.cpp
    filters/generator_fm_filter.cpp
    pipeline/converter.cpp
    application/args_parser.cpp
    application/application.cpp
)

add_executable(sound_processor main.cpp ${SOURCES})
target_include_directories(sound_processor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(test_sound_processor tests/test_main.cpp ${SOURCES})
target_include_directories(test_sound_processor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})