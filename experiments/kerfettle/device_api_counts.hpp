// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include <array>
#include <cstdint>
#include <vector>

namespace gramix {
using ApiCounts = std::array<std::uint64_t, 4>;
ApiCounts count_device_apis(const std::vector<std::int32_t>& tags);
}
