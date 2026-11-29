#!/bin/bash -eu
cmake -S . -B build-fuzz \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_EXE_LINKER_FLAGS='-Wl,-rpath,$ORIGIN/lib' \
    -DPODOFO_BUILD_STATIC=TRUE \
    -DPODOFO_BUILD_FUZZERS=TRUE \
    -DPODOFO_BUILD_TEST=FALSE \
    -DPODOFO_BUILD_EXAMPLES=FALSE
cmake --build build-fuzz -j$(nproc) --target podofo_load_fuzzer podofo_tokenizer_fuzzer
find build-fuzz -type f -name 'podofo_*_fuzzer' -exec cp {} $OUT/ \;

# The runner image has no freetype/fontconfig/libxml2/openssl: ship them
mkdir -p $OUT/lib
for f in $OUT/podofo_*_fuzzer; do
    ldd "$f" | awk '/=> \// { print $3 }' \
        | grep -vE '/(libc|libm|libdl|librt|libpthread|ld-linux[^/]*)\.so' \
        | xargs -r -I{} cp -L -n {} $OUT/lib/
done

# Seed corpus from the test resources
zip -j -q $OUT/podofo_load_fuzzer_seed_corpus.zip extern/resources/*.pdf || true
