cmake_minimum_required(VERSION 3.16)
project(SoundProcessor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Connect catch2 using FetchContent
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

# Main project
add_executable(sound_processor
    main.cpp
    application.cpp
    waveform.cpp
    args_parser.cpp
    pipeline.cpp
    cmd_line_args_2_pipeline_converter.cpp
    filter_producers.cpp
    wav_reader.cpp
    wav_writer.cpp
    filters/ampl_filter.cpp
    filters/normalize_filter.cpp
    filters/silence_filter.cpp
    filters/sin_gen_filter.cpp
    filters/timestretch_filter.cpp
    filters/lowpass_filter.cpp
    filters/am_gen_filter.cpp
    filters/fm_gen_filter.cpp
)

# Tests
add_executable(sound_processor_tests
    tests/waveform_test.cpp
    tests/wav_reader_test.cpp
    tests/wav_writer_test.cpp
    tests/pipeline_test.cpp
    tests/args_parser_test.cpp
    tests/normalize_filter_test.cpp
    tests/ampl_filter_test.cpp
    waveform.cpp
    wav_reader.cpp
    wav_writer.cpp
    pipeline.cpp
    args_parser.cpp
    filters/normalize_filter.cpp
    filters/ampl_filter.cpp
    filters/silence_filter.cpp
    filters/sin_gen_filter.cpp
    filters/timestretch_filter.cpp
    filters/lowpass_filter.cpp
    filters/am_gen_filter.cpp
    filters/fm_gen_filter.cpp
)

target_link_libraries(sound_processor_tests PRIVATE Catch2::Catch2WithMain)

target_include_directories(sound_processor_tests PRIVATE ${CMAKE_SOURCE_DIR})

target_compile_definitions(sound_processor_tests PRIVATE PROJECT_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
