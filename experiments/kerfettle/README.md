# Optional Kerfettle hardware reporting kernels

The CPU device label displays at least one thread when the host reports zero. The experiment implements this normalization in Kerfettle. Inputs are public hardware counts. Runtime worker selection, key generation, cryptography and GPU execution keep their existing paths.

Default builds use the original std::max expression and require only the normal Gramix toolchain. With the option enabled, a C ABI adapter calls the scalar object for counts representable in i32. It verifies the returned count and uses the reference when the result differs or the input exceeds INT32_MAX. An explicitly enabled build with a missing or incompatible compiler fails during configuration.

The device JSON listing includes `api_counts` with public counts for CPU, Vulkan, CUDA and HIP. One device can contribute to multiple entries. The optional module computes those counts with a bounded loop over its borrowed input and writes four values to the caller's buffer. C++ computes the same counts with the flag disabled or on a nonzero kernel status.

See the [Kerfettle embedding guide](https://bedplate-systems.github.io/kerfettle-docs/embedding/) for object builds, slice signatures and host buffer requirements.

Build [Bedplate Kerfettle](https://github.com/Bedplate-Systems/kerfettle) at commit 9e418b0bd03a1be61029bd2008a3b59e47a31ef5 using cargo build --release --locked. Use Clang 20.1.8 on PATH or set KERFETTLE_CLANG. On Windows use an x64 Developer PowerShell. Add these options to the normal Gramix CMake configuration:

    -DGRAMIX_ENABLE_KERFETTLE=ON -DGRAMIX_KERFETTLE_COMPILER=/absolute/path/to/kerfettle

To check the integration without fetching Gramix application dependencies:

    cmake -S experiments/kerfettle -B build/display -DGRAMIX_ENABLE_KERFETTLE=ON -DGRAMIX_KERFETTLE_COMPILER=/absolute/path/to/kerfettle
    cmake --build build/display --config Release
    ctest --test-dir build/display -C Release --output-on-failure

Repeat in a new directory without either variable to exercise the fallback. Run display_test --bench from each build for the checksum and elapsed nanoseconds. The operation is deliberately tiny and the baseline loop can be simplified by an optimizer. This experiment evaluates interoperability. Next verify other host toolchains and preserve this reference before adding larger public computation kernels.
