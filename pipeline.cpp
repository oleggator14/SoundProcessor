#include "pipeline.h"

// --- Apply all filters to the given waveform ---
State Pipeline::apply(Waveform* sound)
{
    for(auto& filter: _filters)
    {
        State state = filter->apply(sound);
        if(state != State::OK)
            return state;
    }
    return State::OK;
}

void Pipeline::addFilter(std::unique_ptr<IFilter> filter)
{
    _filters.push_back(std::move(filter));
}

size_t Pipeline::filterCount() const { return _filters.size(); }

const IFilter* Pipeline::operator[](size_t ind) const
{
    return _filters[ind].get();
}
