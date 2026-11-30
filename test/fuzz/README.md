# Fuzzing

Two libFuzzer harnesses:

- `podofo_load_fuzzer`: loads a PDF from memory, decodes every stream,
  extracts text from the first pages and saves the document again
- `podofo_tokenizer_fuzzer`: reads arbitrary bytes as a content stream

Local build with clang:

```sh
FLAGS="-fsanitize=address,undefined,fuzzer-no-link -g -O1"
cmake -B build-fuzz -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_C_FLAGS="$FLAGS" -DCMAKE_CXX_FLAGS="$FLAGS" \
  -DPODOFO_BUILD_STATIC=TRUE -DPODOFO_BUILD_FUZZERS=TRUE -DPODOFO_BUILD_TEST=FALSE
cmake --build build-fuzz --target podofo_load_fuzzer podofo_tokenizer_fuzzer
mkdir -p corpus && cp extern/resources/*.pdf corpus/
./build-fuzz/target/podofo_load_fuzzer corpus
```

`.clusterfuzzlite/` runs the same harnesses on pull requests.
