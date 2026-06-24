#include "application.h"
#include "args_parser.h"
#include "pipeline/converter.h"
#include "waveform/wav_io.h"
#include <iostream>

int Application::run(int argc, char* argv[])
{
    ArgsParser parser;
    ArgsParser::Result res = parser.parse(argc, argv);

    if(res == ArgsParser::Result::noArgs)
    {
        printHelp();
        return 0;
    }
    if(res == ArgsParser::Result::badArgs)
    {
        std::cerr << "Error: invalid arguments\n";
        return 1;
    }

    try
    {
        Waveform waveform;
        if(parser.hasInputFile())
            waveform = WavReader::read(parser.getInputFile());

        Converter converter;
        Pipeline pipeline =
            converter.buildPipeline(parser.getFilterDescriptors());
        pipeline.apply(waveform);

        if(parser.hasOutputFile())
            WavWriter::write(parser.getOutputFile(), waveform);
    }
    catch(const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}

void Application::printHelp()
{
    std::cout << "Sound Processor\n\n"
              << "Usage:\n"
              << "  sound_processor [-i input.wav] [-o output.wav] [-f filter "
                 "params...]\n\n"
              << "Filters:\n"
              << "  ampl <factor>\n"
              << "  normalize [peak]\n"
              << "  silence <unit> <start> <end>\n"
              << "  timestretch <factor>\n"
              << "  lowpass <window_size>\n"
              << "  generator sin <freq_hz> <dur_ms>\n"
              << "  generator am <amp> <carrier> <mod> <depth> <dur_ms>\n"
              << "  generator fm <amp> <carrier> <mod> <dev> <dur_ms>\n";
}