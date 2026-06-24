#pragma once

#include "filter_descriptor.h"
#include "pipeline.h"

#include <vector>

class Converter
{
public:
    Pipeline
    buildPipeline(const std::vector<FilterDescriptor>& descriptors) const;
};