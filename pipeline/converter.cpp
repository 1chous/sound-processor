#include "converter.h"
#include "filters/ampl_filter.h"
#include "filters/generator_am_filter.h"
#include "filters/generator_fm_filter.h"
#include "filters/generator_sin_filter.h"
#include "filters/lowpass_filter.h"
#include "filters/normalize_filter.h"
#include "filters/silence_filter.h"
#include "filters/timestretch_filter.h"
#include <map>
#include <stdexcept>

using Params = std::vector<std::string>;
using Producer = std::unique_ptr<IFilter> (*)(const Params&);

static std::unique_ptr<IFilter> makeAmpl(const Params& params)
{
    if(params.size() != 1)
        throw std::invalid_argument("ampl: expected 1 parameter");
    return std::make_unique<AmplFilter>(std::stod(params[0]));
}

static std::unique_ptr<IFilter> makeNormalize(const Params& params)
{
    double peak = 1.0;
    if(params.size() == 1)
        peak = std::stod(params[0]);
    else if(!params.empty())
        throw std::invalid_argument("normalize: expected 0 or 1 parameters");
    return std::make_unique<NormalizeFilter>(peak);
}

static std::unique_ptr<IFilter> makeSilence(const Params& params)
{
    if(params.size() != 3)
        throw std::invalid_argument(
            "silence: expected 3 parameters (unit start end)");
    return std::make_unique<SilenceFilter>(params[0], std::stod(params[1]),
                                           std::stod(params[2]));
}

static std::unique_ptr<IFilter> makeTimestretch(const Params& params)
{
    if(params.size() != 1)
        throw std::invalid_argument("timestretch: expected 1 parameter");
    return std::make_unique<TimestretchFilter>(std::stod(params[0]));
}

static std::unique_ptr<IFilter> makeLowpass(const Params& params)
{
    if(params.size() != 1)
        throw std::invalid_argument("lowpass: expected 1 parameter");
    return std::make_unique<LowpassFilter>(std::stoi(params[0]));
}

static std::unique_ptr<IFilter> makeGenerator(const Params& params)
{
    if(params.empty())
        throw std::invalid_argument("generator: subtype required (sin/am/fm)");

    const std::string& type = params[0];

    if(type == "sin")
    {
        if(params.size() != 3)
            throw std::invalid_argument(
                "generator sin: expected freq_hz and duration_ms");
        return std::make_unique<GeneratorSinFilter>(std::stod(params[1]),
                                                    std::stod(params[2]));
    }
    if(type == "am")
    {
        if(params.size() != 6)
            throw std::invalid_argument("generator am: expected 5 parameters");
        return std::make_unique<GeneratorAmFilter>(
            std::stod(params[1]), std::stod(params[2]), std::stod(params[3]),
            std::stod(params[4]), std::stod(params[5]));
    }
    if(type == "fm")
    {
        if(params.size() != 6)
            throw std::invalid_argument("generator fm: expected 5 parameters");
        return std::make_unique<GeneratorFmFilter>(
            std::stod(params[1]), std::stod(params[2]), std::stod(params[3]),
            std::stod(params[4]), std::stod(params[5]));
    }

    throw std::invalid_argument("Unknown generator type: " + type);
}

static const std::map<std::string, Producer>& getRegistry()
{
    static const std::map<std::string, Producer> REGISTRY = {
        {"ampl", makeAmpl},       {"normalize", makeNormalize},
        {"silence", makeSilence}, {"timestretch", makeTimestretch},
        {"lowpass", makeLowpass}, {"generator", makeGenerator},
    };
    return REGISTRY;
}

Pipeline
Converter::buildPipeline(const std::vector<FilterDescriptor>& descriptors) const
{
    const auto& registry = getRegistry();
    Pipeline pipeline;

    for(const auto& desc: descriptors)
    {
        auto iter = registry.find(desc.name);
        if(iter == registry.end())
            throw std::invalid_argument("Unknown filter: " + desc.name);

        pipeline.addFilter(iter->second(desc.params));
    }

    return pipeline;
}