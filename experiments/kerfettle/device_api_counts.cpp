// SPDX-License-Identifier: AGPL-3.0-only
#include "device_api_counts.hpp"
#include <limits>

#ifdef GRAMIX_ENABLE_KERFETTLE
extern "C" std::int32_t gramix_api_counts(const std::int32_t*, std::int32_t,
                                           std::int32_t*, std::int32_t);
#endif

namespace gramix {
ApiCounts count_device_apis(const std::vector<std::int32_t>& tags) {
#ifdef GRAMIX_ENABLE_KERFETTLE
    if (tags.size() <= static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())) {
        std::array<std::int32_t, 4> counts{};
        if (gramix_api_counts(tags.data(), static_cast<std::int32_t>(tags.size()),
                             counts.data(), static_cast<std::int32_t>(counts.size())) == 0) {
            return {static_cast<std::uint64_t>(counts[0]), static_cast<std::uint64_t>(counts[1]),
                    static_cast<std::uint64_t>(counts[2]), static_cast<std::uint64_t>(counts[3])};
        }
    }
#endif
    ApiCounts counts{};
    for (const auto tag : tags) {
        if (tag >= 0 && static_cast<std::size_t>(tag) < counts.size())
            ++counts[static_cast<std::size_t>(tag)];
    }
    return counts;
}
}
