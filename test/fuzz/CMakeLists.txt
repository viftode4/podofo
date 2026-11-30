# libFuzzer harnesses. OSS-Fuzz and ClusterFuzzLite set LIB_FUZZING_ENGINE
# in the environment; a plain local build falls back to -fsanitize=fuzzer
if(DEFINED ENV{LIB_FUZZING_ENGINE})
    set(PODOFO_FUZZING_ENGINE $ENV{LIB_FUZZING_ENGINE})
else()
    set(PODOFO_FUZZING_ENGINE -fsanitize=fuzzer)
endif()

foreach(fuzzer podofo_load_fuzzer podofo_tokenizer_fuzzer)
    add_executable(${fuzzer} ${fuzzer}.cpp)
    target_link_libraries(${fuzzer} PRIVATE podofo::podofo ${PODOFO_FUZZING_ENGINE})
endforeach()
