/*
 * Copyright (C) 2026 lovlydev.
 * SPDX-License-Identifier: AGPL-3.0-only
 *
 * This file is part of Gramix.
 *
 * See LICENSE for details.
 */

#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>

#ifdef GRAMIX_ENABLE_KERFETTLE
extern "C" std::int32_t gramix_display_threads(std::int32_t);
#endif

namespace gramix {
inline unsigned display_threads(unsigned count) {
    const auto reference = std::max(1u, count);
#ifdef GRAMIX_ENABLE_KERFETTLE
    if (count <= static_cast<unsigned>(std::numeric_limits<std::int32_t>::max())) {
        const auto candidate = gramix_display_threads(static_cast<std::int32_t>(count));
        if (candidate > 0 && static_cast<unsigned>(candidate) == reference)
            return static_cast<unsigned>(candidate);
    }
#endif
    return reference;
}
}
