/*
 * Copyright (C) 2026 lovlydev.
 * SPDX-License-Identifier: AGPL-3.0-only
 *
 * This file is part of Gramix.
 *
 * See LICENSE for details.
 */

#include "display_threads.hpp"
#include <chrono>
#include <iostream>

int main(int argc, char**) {
    auto check = [](unsigned n) {
        const auto reference = std::max(1u, n);
#ifdef GRAMIX_ENABLE_KERFETTLE
        if (n <= INT32_MAX && static_cast<unsigned>(gramix_display_threads(n)) != reference)
            return false;
#endif
        return gramix::display_threads(n) == reference;
    };
    for (unsigned n = 0; n < 65536; ++n) if (!check(n)) return 1;
    for (unsigned n : {unsigned(INT32_MAX), unsigned(INT32_MAX)+1, UINT32_MAX})
        if (!check(n)) return 2;
    if (argc > 1) {
        const auto start = std::chrono::steady_clock::now();
        std::uint64_t total = 0;
        for (unsigned i = 0; i < 10000000; ++i) total += gramix::display_threads(i);
        std::cout << "checksum " << total << " ns "
                  << std::chrono::duration_cast<std::chrono::nanoseconds>(
                     std::chrono::steady_clock::now() - start).count() << '\n';
    }
}
