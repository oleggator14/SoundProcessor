#include <catch2/catch_shim.hpp>

#include <cstddef>

#include "args_parser.h"

namespace {

// Helper to build argv from a vector of strings (without copying — just
// pointers). The literals must outlive the parser.
template <size_t TNum> char** makeArgv(const char* (&array)[TNum])
{
    return const_cast<char**>(array);
}

}  // namespace

TEST_CASE("ArgsParser returns NO_ARGS when only program name is given",
          "[args_parser]")
{
    const char* args[] = {"sound_processor"};
    ArgsParser parser;
    REQUIRE(parser.parse(1, makeArgv(args)) == ArgsParser::Result::NO_ARGS);
}

TEST_CASE("ArgsParser parses -i and -o", "[args_parser]")
{
    const char* args[] = {"sound_processor", "-i", "in.wav", "-o", "out.wav"};
    ArgsParser parser;
    REQUIRE(parser.parse(5, makeArgv(args)) == ArgsParser::Result::OK);
    REQUIRE(std::string(parser.getInFileName()) == "in.wav");
    REQUIRE(std::string(parser.getOutFileName()) == "out.wav");
    REQUIRE(parser.getFilterDescriptors().empty());
}

TEST_CASE("ArgsParser parses single filter", "[args_parser]")
{
    const char* args[] = {"sound_processor", "-f", "ampl", "0.8"};
    ArgsParser parser;
    REQUIRE(parser.parse(4, makeArgv(args)) == ArgsParser::Result::OK);

    const auto& descriptors = parser.getFilterDescriptors();
    REQUIRE(descriptors.size() == 1);
    REQUIRE(std::string(descriptors[0].name) == "ampl");
    REQUIRE(descriptors[0].params.size() == 1);
    REQUIRE(std::string(descriptors[0].params[0]) == "0.8");
}

TEST_CASE("ArgsParser parses multiple filters with mixed param counts",
          "[args_parser]")
{
    const char* args[] = {
        "sound_processor", "-i",  "in.wav", "-f",  "ampl", "0.8",    "-f",
        "silence",         "sec", "0.2",    "0.4", "-o",   "out.wav"};
    ArgsParser parser;
    REQUIRE(parser.parse(13, makeArgv(args)) == ArgsParser::Result::OK);

    REQUIRE(std::string(parser.getInFileName()) == "in.wav");
    REQUIRE(std::string(parser.getOutFileName()) == "out.wav");

    const auto& descriptors = parser.getFilterDescriptors();
    REQUIRE(descriptors.size() == 2);

    REQUIRE(std::string(descriptors[0].name) == "ampl");
    REQUIRE(descriptors[0].params.size() == 1);

    REQUIRE(std::string(descriptors[1].name) == "silence");
    REQUIRE(descriptors[1].params.size() == 3);
    REQUIRE(std::string(descriptors[1].params[0]) == "sec");
    REQUIRE(std::string(descriptors[1].params[1]) == "0.2");
    REQUIRE(std::string(descriptors[1].params[2]) == "0.4");
}

TEST_CASE("ArgsParser handles filter with no params", "[args_parser]")
{
    const char* args[] = {"sound_processor", "-f", "normalize"};
    ArgsParser parser;
    REQUIRE(parser.parse(3, makeArgv(args)) == ArgsParser::Result::OK);

    const auto& descriptors = parser.getFilterDescriptors();
    REQUIRE(descriptors.size() == 1);
    REQUIRE(std::string(descriptors[0].name) == "normalize");
    REQUIRE(descriptors[0].params.empty());
}

TEST_CASE("ArgsParser returns BAD_ARGS for -i without value", "[args_parser]")
{
    const char* args[] = {"sound_processor", "-i"};
    ArgsParser parser;
    REQUIRE(parser.parse(2, makeArgv(args)) == ArgsParser::Result::BAD_ARGS);
}

TEST_CASE("ArgsParser returns BAD_ARGS for -f without filter name",
          "[args_parser]")
{
    const char* args[] = {"sound_processor", "-f"};
    ArgsParser parser;
    REQUIRE(parser.parse(2, makeArgv(args)) == ArgsParser::Result::BAD_ARGS);
}

TEST_CASE("ArgsParser returns BAD_ARGS for unknown token", "[args_parser]")
{
    const char* args[] = {"sound_processor", "-x", "value"};
    ArgsParser parser;
    REQUIRE(parser.parse(3, makeArgv(args)) == ArgsParser::Result::BAD_ARGS);
}

TEST_CASE("ArgsParser returns BAD_ARGS for duplicate -i", "[args_parser]")
{
    const char* args[] = {"sound_processor", "-i", "a.wav", "-i", "b.wav"};
    ArgsParser parser;
    REQUIRE(parser.parse(5, makeArgv(args)) == ArgsParser::Result::BAD_ARGS);
}
