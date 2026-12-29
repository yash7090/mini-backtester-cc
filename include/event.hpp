#pragma once
#include <cstdint>
#include <limits>

constexpr std::uint64_t UNDEF_TIMESTAMP =
    std::numeric_limits<std::uint64_t>::max();

struct Event {
  std::uint64_t ts_recv;
  std::int64_t bid_px;
  std::int64_t ask_px;
};
