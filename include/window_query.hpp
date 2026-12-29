#pragma once
#include "event.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

struct QueryResult {
  std::vector<std::size_t> ordinals;
  std::size_t blocks_scanned = 0;
};

std::vector<std::size_t> query_linear(std::span<const Event> events,
                                      std::uint64_t start, std::uint64_t end);

class BlockIndex {
public:
  BlockIndex(std::span<const Event> events, std::size_t block_size);
  QueryResult query(std::uint64_t start, std::uint64_t end) const;

private:
  struct Block {
    std::size_t first;
    std::size_t count;
    std::uint64_t min_ts;
    std::uint64_t max_ts;
  };
  std::span<const Event> events_;
  std::vector<Block> blocks_;
};
