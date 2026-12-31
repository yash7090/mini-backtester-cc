#pragma once
#include "event.hpp"
#include "simulator.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

struct RunResult {
  std::int64_t cash = 0;
  std::int64_t position = 0;
  bool operator==(const RunResult &) const = default;
};

RunResult run_one(std::span<const Event> events, Params params);

std::vector<RunResult> run_sweep(std::span<const Event> events,
                                 std::span<const Params> variants,
                                 std::size_t workers);
