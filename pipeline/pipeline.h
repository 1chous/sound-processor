#pragma once
#include "filters/i_filter.h"
#include <memory>
#include <vector>

class Pipeline
{
public:
    Pipeline() = default;
    ~Pipeline() = default;

    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;
    Pipeline(Pipeline&&) = default;
    Pipeline& operator=(Pipeline&&) = default;

    void addFilter(std::unique_ptr<IFilter> filter)
    {
        filters_.push_back(std::move(filter));
    }

    void apply(Waveform& waveform)
    {
        for(auto& f: filters_)
            f->apply(waveform);
    }

    size_t size() const { return filters_.size(); }

private:
    std::vector<std::unique_ptr<IFilter>> filters_;
};