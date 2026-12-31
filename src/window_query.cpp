#include "window_query.hpp"
#include <algorithm>
#include <stdexcept>

std::vector<std::size_t> query_linear(std::span<const Event> events,
                                      std::uint64_t start, std::uint64_t end) {
  std::vector<std::size_t> result;
  for (std::size_t i = 0; i < events.size(); i++) {
    if (start <= events[i].ts_recv && events[i].ts_recv < end) {
      result.push_back(i);
    }
  }
  return result;
}

BlockIndex::BlockIndex(std::span<const Event> events, std::size_t block_size)
    : events_(events) {
  if (block_size == 0) {
    throw std::invalid_argument("block_size must be at least 1");
  }
  for (std::size_t i = 0; i < events_.size(); i += block_size) {
    Block block;
    block.first = i;
    block.min_ts = UNDEF_TIMESTAMP;
    block.max_ts = 0;
    const std::size_t block_end = std::min(i + block_size, events_.size());
    block.count = block_end - i;
    for (std::size_t j = i; j < block_end; j++) {
      if (events_[j].ts_recv == UNDEF_TIMESTAMP)
        continue;
      block.min_ts = std::min(block.min_ts, events_[j].ts_recv);
      block.max_ts = std::max(block.max_ts, events_[j].ts_recv);
    }

    blocks_.push_back(block);
  }
}

QueryResult BlockIndex::query(std::uint64_t start, std::uint64_t end) const {
  QueryResult result;
  for (const Block &block : blocks_) {
    if (block.max_ts < start || block.min_ts >= end) {
      continue;
    }
    result.blocks_scanned++;
    for (std::size_t i = block.first; i < block.first + block.count; i++) {
      if (start <= events_[i].ts_recv && events_[i].ts_recv < end) {
        result.ordinals.push_back(i);
      }
    }
  }
  return result;
}
