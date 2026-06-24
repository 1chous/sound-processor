#include "application/args_parser.h"
#include "filters/ampl_filter.h"
#include "filters/generator_am_filter.h"
#include "filters/generator_fm_filter.h"
#include "filters/generator_sin_filter.h"
#include "filters/lowpass_filter.h"
#include "filters/normalize_filter.h"
#include "filters/silence_filter.h"
#include "filters/timestretch_filter.h"
#include "pipeline/converter.h"
#include "pipeline/pipeline.h"
#include "waveform/wav_header.h"
#include "waveform/wav_io.h"
#include "waveform/waveform.h"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <stdexcept>

static int passed = 0;
static int failed = 0;

#define CHECK(expr)                                                       \
    do                                                                    \
    {                                                                     \
        if (expr)                                                         \
        {                                                                 \
            ++passed;                                                     \
        }                                                                 \
        else                                                              \
        {                                                                 \
            ++failed;                                                     \
            std::cerr << "FAILED: " << #expr << " at " << __FILE__ << ":" \
                      << __LINE__ << "\n";                                \
        }                                                                 \
    } while (0)

#define CHECK_THROWS(expr)                                                    \
    do                                                                        \
    {                                                                         \
        bool thrown = false;                                                  \
        try                                                                   \
        {                                                                     \
            (void)(expr);                                                     \
        }                                                                     \
        catch (...)                                                           \
        {                                                                     \
            thrown = true;                                                    \
        }                                                                     \
        if (thrown)                                                           \
        {                                                                     \
            ++passed;                                                         \
        }                                                                     \
        else                                                                  \
        {                                                                     \
            ++failed;                                                         \
            std::cerr << "FAILED (no throw): " << #expr << " at " << __FILE__ \
                      << ":" << __LINE__ << "\n";                             \
        }                                                                     \
    } while (0)

static bool nearEqual(double valueA, double valueB, double eps)
{
    return std::abs(valueA - valueB) <= eps;
}

static void testWaveform()
{
    std::cout << "[ Waveform ]\n";

    Waveform empty;
    CHECK(empty.getSampleCount() == 0);

    Waveform silence(44100);
    CHECK(silence.getSampleCount() == 44100);
    CHECK(nearEqual(silence.getDuration(), 1.0, 1e-9));
    CHECK(silence[0] == 0);
    CHECK(silence[44099] == 0);
}

static void testWavHeaderSizes()
{
    std::cout << "[ WAV header sizes ]\n";

    CHECK(sizeof(RiffHeader) == 12);
    CHECK(sizeof(FmtSubchunk) == 24);
    CHECK(sizeof(DataSubchunkHeader) == 8);
}

static void testWavRoundTrip()
{
    std::cout << "[ WAV round-trip ]\n";
    std::vector<int16_t> data = {0, 1000, -1000, 32767, -32768};
    Waveform original(data);
    std::string path = "test_roundtrip.wav";
    WavWriter::write(path, original);
    Waveform loaded = WavReader::read(path);
    CHECK(loaded.getSampleCount() == original.getSampleCount());
    for (size_t i = 0; i < original.getSampleCount(); ++i)
        CHECK(loaded[i] == original[i]);
    std::filesystem::remove(path);
    CHECK_THROWS(WavReader::read("nonexistent.wav"));
}

static void testAmplFilter()
{
    std::cout << "[ AmplFilter ]\n";

    Waveform wav(std::vector<int16_t>{100, -100, 16000});
    AmplFilter doubler(2.0);
    doubler.apply(wav);
    CHECK(wav[0] == 200);
    CHECK(wav[1] == -200);
    CHECK(wav[2] == 32000);

    Waveform overflow(std::vector<int16_t>{20000});
    AmplFilter loud(2.0);
    loud.apply(overflow);
    CHECK(overflow[0] == 32767);
    CHECK_THROWS(AmplFilter(-1.0));
}

static void testNormalizeFilter()
{
    std::cout << "[ NormalizeFilter ]\n";

    Waveform wav(std::vector<int16_t>{100, -200, 150});
    NormalizeFilter full(1.0);
    full.apply(wav);
    CHECK(std::abs(static_cast<int>(wav[1])) == 32767);

    Waveform half(std::vector<int16_t>{0, 100, -100});
    NormalizeFilter halfPeak(0.5);
    halfPeak.apply(half);
    int maxAbs = std::max(std::abs(static_cast<int>(half[1])),
                          std::abs(static_cast<int>(half[2])));
    CHECK(nearEqual(maxAbs, 16383, 1));

    Waveform silence(std::vector<int16_t>{0, 0, 0});
    NormalizeFilter zeroSafe(1.0);
    zeroSafe.apply(silence);
    CHECK(silence[0] == 0);
}

static void testSilenceFilter()
{
    std::cout << "[ SilenceFilter ]\n";

    Waveform wav(std::vector<int16_t>{1, 2, 3, 4, 5});
    SilenceFilter inserter("sec", 0.0, 1.0);
    inserter.apply(wav);
    CHECK(wav.getSampleCount() == 5 + 44100);
    CHECK(wav[0] == 0);
    CHECK(wav[44100] == 1);
}

static void testTimestretchFilter()
{
    std::cout << "[ TimestretchFilter ]\n";

    Waveform wav(std::vector<int16_t>{0, 100});
    TimestretchFilter slower(2.0);
    slower.apply(wav);
    CHECK(wav.getSampleCount() == 4);
    CHECK(wav[0] == 0);
    CHECK(nearEqual(wav[2], 100, 1));
}

static void testLowpassFilter()
{
    std::cout << "[ LowpassFilter ]\n";

    Waveform wav(std::vector<int16_t>{0, 0, 300, 0, 0});
    LowpassFilter smoother(3);
    smoother.apply(wav);
    CHECK(wav[2] == 100);
    CHECK(wav[1] == 100);
    CHECK(wav[3] == 100);
    CHECK_THROWS(LowpassFilter(4));
}

static void testGeneratorSin()
{
    std::cout << "[ GeneratorSinFilter ]\n";

    Waveform wav;
    GeneratorSinFilter sine(440.0, 1000.0);
    sine.apply(wav);
    CHECK(wav.getSampleCount() == 44100);

    Waveform short_wav;
    GeneratorSinFilter shortSine(440.0, 100.0);
    shortSine.apply(short_wav);
    CHECK(short_wav[0] == 0);
}

static void testGeneratorAm()
{
    std::cout << "[ GeneratorAmFilter ]\n";

    Waveform wav;
    GeneratorAmFilter modulated(0.5, 440.0, 5.0, 0.5, 500.0);
    modulated.apply(wav);
    CHECK(wav.getSampleCount() == 22050);
}

static void testGeneratorFm()
{
    std::cout << "[ GeneratorFmFilter ]\n";

    Waveform wav;
    GeneratorFmFilter fm(0.8, 440.0, 5.0, 100.0, 500.0);
    fm.apply(wav);
    CHECK(wav.getSampleCount() == 22050);
    CHECK_THROWS(GeneratorFmFilter(0.5, 440.0, 0.0, 100.0, 500.0));
}

static void testArgsParser()
{
    std::cout << "[ ArgsParser ]\n";

    {
        ArgsParser parser;
        char arg0[] = "prog";
        char *argv[] = {arg0};
        CHECK(parser.parse(1, argv) == ArgsParser::Result::noArgs);
    }

    {
        ArgsParser parser;
        char arg0[] = "prog";
        char arg1[] = "-i";
        char arg2[] = "in.wav";
        char arg3[] = "-o";
        char arg4[] = "out.wav";
        char *argv[] = {arg0, arg1, arg2, arg3, arg4};
        CHECK(parser.parse(5, argv) == ArgsParser::Result::ok);
        CHECK(parser.getInputFile() == "in.wav");
        CHECK(parser.getOutputFile() == "out.wav");
        CHECK(parser.getFilterDescriptors().empty());
    }

    {
        ArgsParser parser;
        char arg0[] = "prog";
        char arg1[] = "-f";
        char arg2[] = "ampl";
        char arg3[] = "2.0";
        char *argv[] = {arg0, arg1, arg2, arg3};
        CHECK(parser.parse(4, argv) == ArgsParser::Result::ok);
        CHECK(parser.getFilterDescriptors().size() == 1);
        CHECK(parser.getFilterDescriptors()[0].name == "ampl");
        CHECK(parser.getFilterDescriptors()[0].params[0] == "2.0");
    }

    {
        ArgsParser parser;
        char arg0[] = "prog";
        char arg1[] = "-i";
        char *argv[] = {arg0, arg1};
        CHECK(parser.parse(2, argv) == ArgsParser::Result::badArgs);
    }

    {
        ArgsParser parser;
        char arg0[] = "prog";
        char arg1[] = "--help";
        char *argv[] = {arg0, arg1};
        CHECK(parser.parse(2, argv) == ArgsParser::Result::badArgs);
    }
}

static void testConverter()
{
    std::cout << "[ Converter ]\n";

    Converter converter;

    {
        std::vector<FilterDescriptor> descs;
        Pipeline pipeline = converter.buildPipeline(descs);
        CHECK(pipeline.size() == 0);
    }

    {
        std::vector<FilterDescriptor> descs;
        descs.push_back({"ampl", {"2.0"}});
        descs.push_back({"normalize", {}});
        descs.push_back({"lowpass", {"3"}});
        Pipeline pipeline = converter.buildPipeline(descs);
        CHECK(pipeline.size() == 3);
    }

    {
        std::vector<FilterDescriptor> descs;
        descs.push_back({"unknown_filter", {}});
        CHECK_THROWS(converter.buildPipeline(descs));
    }

    {
        std::vector<FilterDescriptor> descs;
        descs.push_back({"ampl", {}});
        CHECK_THROWS(converter.buildPipeline(descs));
    }
}

static void testPipeline()
{
    std::cout << "[ Pipeline ]\n";

    Waveform wav(std::vector<int16_t>{100, 200, 300});
    Pipeline pipeline;
    pipeline.addFilter(std::make_unique<AmplFilter>(2.0));
    pipeline.addFilter(std::make_unique<AmplFilter>(0.5));
    pipeline.apply(wav);
    CHECK(wav[0] == 100);
    CHECK(wav[1] == 200);
    CHECK(wav[2] == 300);
}

int main()
{
    testWaveform();
    testWavHeaderSizes();
    testWavRoundTrip();
    testAmplFilter();
    testNormalizeFilter();
    testSilenceFilter();
    testTimestretchFilter();
    testLowpassFilter();
    testGeneratorSin();
    testGeneratorAm();
    testGeneratorFm();
    testArgsParser();
    testConverter();
    testPipeline();
    std::cout << "\nPassed: " << passed << ", Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}