#include "args_parser.h"
#include <cstring>

ArgsParser::Result ArgsParser::parse(int argc, char* argv[])
{
    if(argc <= 1)
        return Result::noArgs;

    inputFile_.clear();
    outputFile_.clear();
    descriptors_.clear();

    int i = 1;
    while(i < argc)
    {
        if(std::strcmp(argv[i], "-i") == 0)
        {
            if(++i >= argc)
                return Result::badArgs;
            inputFile_ = argv[i];
        }
        else if(std::strcmp(argv[i], "-o") == 0)
        {
            if(++i >= argc)
                return Result::badArgs;
            outputFile_ = argv[i];
        }
        else if(std::strcmp(argv[i], "-f") == 0)
        {
            if(++i >= argc)
                return Result::badArgs;

            FilterDescriptor desc;
            desc.name = argv[i];

            while(i + 1 < argc && argv[i + 1][0] != '-')
                desc.params.push_back(argv[++i]);

            descriptors_.push_back(std::move(desc));
        }
        else
        {
            return Result::badArgs;
        }
        ++i;
    }

    return Result::ok;
}