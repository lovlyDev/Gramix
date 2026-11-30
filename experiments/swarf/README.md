# Optional Swarf display kernel

The CPU device label displays at least one thread when the host reports zero. The experiment implements this normalization in Swarf. Inputs are public hardware counts. Runtime worker selection, key generation, cryptography and GPU execution keep their existing paths.

Default builds use the original std::max expression and require only the normal Gramix toolchain. With the option enabled, a C ABI adapter calls the scalar object for counts representable in i32. It verifies the returned count and uses the reference when the result differs or the input exceeds INT32_MAX. An explicitly enabled build with a missing or incompatible compiler fails during configuration.

Build [Bedplate Swarf](https://github.com/Bedplate-Systems/swarf) at commit 2f287d9f3e29d8044c5b1dfd8af8d6f3f3d964ac using cargo build --release --locked. Use Clang 20.1.8 on PATH or set SWARF_CLANG. On Windows use an x64 Developer PowerShell. Add these options to the normal Gramix CMake configuration:

    -DGRAMIX_ENABLE_SWARF=ON -DGRAMIX_SWARF_COMPILER=/absolute/path/to/swarf

To check the integration without fetching Gramix application dependencies:

    cmake -S experiments/swarf -B build/display -DGRAMIX_ENABLE_SWARF=ON -DGRAMIX_SWARF_COMPILER=/absolute/path/to/swarf
    cmake --build build/display --config Release
    ctest --test-dir build/display -C Release --output-on-failure

Repeat in a new directory without either variable to exercise the fallback. Run display_test --bench from each build for the checksum and elapsed nanoseconds. The operation is deliberately tiny and the baseline loop can be simplified by an optimizer. This experiment evaluates interoperability. Next verify other host toolchains and preserve this reference before adding larger public computation kernels.
