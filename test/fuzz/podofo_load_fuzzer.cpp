// libFuzzer harness: parse a PDF from memory, decode every stream,
// walk the pages, extract text and write the document back out.
#include <podofo/podofo.h>

#include <cstddef>
#include <cstdint>
#include <vector>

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
        PdfMemDocument doc;
        doc.LoadFromBuffer(bufferview(reinterpret_cast<const char*>(data), size));

        for (PdfObject* obj : doc.GetObjects())
        {
            if (obj == nullptr)
                continue;
            try
            {
                // GetStream() can return null even when HasStream() is true,
                // when the stream fails to load
                auto stream = obj->GetStream();
                if (stream == nullptr)
                    continue;
                charbuff out;
                stream->CopyTo(out);
            }
            catch (PdfError&) { }
        }

        auto& pages = doc.GetPages();
        unsigned count = pages.GetCount();
        for (unsigned i = 0; i < count && i < 16; i++)
        {
            try
            {
                auto& page = pages.GetPageAt(i);
                (void)page.GetRect();
                std::vector<PdfTextEntry> entries;
                page.ExtractTextTo(entries);
            }
            catch (PdfError&) { }
        }

        charbuff saved;
        ContainerStreamDevice<charbuff> device(saved);
        doc.Save(device);
    }
    catch (PdfError&) { }
    return 0;
}
