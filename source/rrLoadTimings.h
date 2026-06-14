#ifndef rrLoadTimingsH
#define rrLoadTimingsH

namespace rr {

    /**
     * Wall-clock timings, in seconds, for the phases of RoadRunner::load.
     *
     * These are recorded as a side effect of loading a model; they are pure
     * measurement and are not part of model state. The codegen/JIT phases run
     * inside a static factory deep in the LLVM layer (rrllvm::LLVMModelGenerator),
     * far from the owning RoadRunner instance, so they are written into a
     * thread_local instance (see lastLoadTimings) on the loading thread and
     * copied out into the RoadRunner instance once load() returns.
     */
    struct LoadTimings {
        /** fetch the SBML text (URI/file read; ~0 when a string is passed) */
        double read_sec = 0;
        /** libSBML parse: SBML string -> SBMLDocument */
        double parse_sec = 0;
        /** SBML document -> internal model symbols (no LLVM yet) */
        double interpret_sec = 0;
        /** LLVM IR generation for the model functions */
        double codegen_sec = 0;
        /** JIT compile/optimize/materialize of that IR */
        double jit_sec = 0;
        /** 1.0 if the compiled model was served from the in-process model cache
         *  (codegen + JIT skipped), else 0.0 */
        double model_cache_hit = 0;

        void reset() { *this = LoadTimings{}; }
    };

    /**
     * The per-thread load-timing accumulator.
     *
     * RoadRunner::load resets this at entry and records read_sec/parse_sec into
     * it; the LLVM model factory, called synchronously on the same thread, writes
     * the interpret/codegen/JIT phases and the cache-hit flag; load() then copies
     * the result into the owning RoadRunner instance. Defined in rrRoadRunner.cpp.
     */
    LoadTimings& lastLoadTimings();

}

#endif // rrLoadTimingsH
