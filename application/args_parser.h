#pragma once
#include "pipeline/filter_descriptor.h"
#include <string>
#include <vector>

class ArgsParser
{
public:
    enum class Result
    {
        ok,
        noArgs,
        badArgs
    };

    Result parse(int argc, char* argv[]);

    const std::string& getInputFile() const { return inputFile_; }
    const std::string& getOutputFile() const { return outputFile_; }
    const std::vector<FilterDescriptor>& getFilterDescriptors() const
    {
        return descriptors_;
    }
    bool hasInputFile() const { return !inputFile_.empty(); }
    bool hasOutputFile() const { return !outputFile_.empty(); }

private:
    std::string inputFile_;
    std::string outputFile_;
    std::vector<FilterDescriptor> descriptors_;
};