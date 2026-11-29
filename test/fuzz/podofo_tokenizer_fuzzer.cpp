// libFuzzer harness: read arbitrary bytes as a PDF content stream.
#include <podofo/podofo.h>

#include <cstddef>
#include <cstdint>
#include <memory>

using namespace PoDoFo;

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    PdfCommon::SetLogMessageCallback([](PdfLogSeverity, const std::string_view&) { });
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    try
    {
        auto device = std::make_shared<SpanStreamDevice>(
            bufferview(reinterpret_cast<const char*>(data), size));
        PdfContentStreamReader reader(device);
        PdfContent content;
        unsigned n = 0;
        while (n++ < 100000 && reader.TryReadNext(content)) { }
    }
    catch (PdfError&) { }
    return 0;
}
