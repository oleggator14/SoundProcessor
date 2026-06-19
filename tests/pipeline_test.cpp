#include <catch2/catch_shim.hpp>

#include "filters/i_filter.h"
#include "pipeline.h"
#include "waveform.h"

namespace {

// Test filter that records that it was called.
class TestFilter: public IFilter
{
public:
    TestFilter(int* counter, State result = State::OK)
        : _counter(counter), _result(result)
    {
    }

    State apply(Waveform*) override
    {
        ++(*_counter);
        return _result;
    }

private:
    int* _counter;
    State _result;
};

}  // namespace

TEST_CASE("Pipeline applies filters in order", "[pipeline]")
{
    Pipeline pipeline;
    int counter = 0;

    pipeline.addFilter(std::make_unique<TestFilter>(&counter));
    pipeline.addFilter(std::make_unique<TestFilter>(&counter));
    pipeline.addFilter(std::make_unique<TestFilter>(&counter));

    Waveform wfm;
    State result = pipeline.apply(&wfm);

    REQUIRE(result == State::OK);
    REQUIRE(counter == 3);
    REQUIRE(pipeline.filterCount() == 3);
}

TEST_CASE("Pipeline stops on error", "[pipeline]")
{
    Pipeline pipeline;
    int counter = 0;

    pipeline.addFilter(std::make_unique<TestFilter>(&counter, State::OK));
    pipeline.addFilter(std::make_unique<TestFilter>(&counter, State::ERROR));
    pipeline.addFilter(std::make_unique<TestFilter>(&counter, State::OK));

    Waveform wfm;
    State result = pipeline.apply(&wfm);

    REQUIRE(result == State::ERROR);
    REQUIRE(counter == 2);  // third filter shouldn't be called
}

TEST_CASE("Empty pipeline returns OK", "[pipeline]")
{
    Pipeline pipeline;
    Waveform wfm;

    REQUIRE(pipeline.apply(&wfm) == State::OK);
    REQUIRE(pipeline.filterCount() == 0);
}
