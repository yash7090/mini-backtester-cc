#include "window_query.hpp"
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>

using Ordinals = std::vector<std::size_t>;

int failures = 0;

void check(bool ok, const char *what) {
  if (!ok) {
    std::cout << "FAILED: " << what << "\n";
    failures++;
  }
}

std::vector<Event> make_events(const std::vector<std::uint64_t> &times) {
  std::vector<Event> events;
  for (std::uint64_t t : times) {
    events.push_back({t, 0, 0});
  }
  return events;
}

void hand_example() {
  // Blocks of 3: [90,121,95] [117,109,108] [118,110,110] [undefined,150]
  const auto events = make_events(
      {90, 121, 95, 117, 109, 108, 118, 110, 110, UNDEF_TIMESTAMP, 150});
  const Ordinals expected = {3, 4, 5, 7, 8};
  check(query_linear(events, 108, 118) == expected, "linear: by hand");

  const BlockIndex index(events, 3);
  const QueryResult r = index.query(108, 118);
  check(r.ordinals == expected, "block skipping: by hand");
  check(r.blocks_scanned == 3, "block skipping: skips only the last block");
  check(index.query(200, 300).ordinals.empty(),
        "block skipping: window with no events returns nothing");
  check(index.query(200, 300).blocks_scanned == 0,
        "block skipping: window with no events opens no blocks");
  check(
      index.query(80, 90).blocks_scanned == 0,
      "block skipping: skips a block that starts exactly at the window's end");
}

void test_random() {
  std::mt19937 rng(42);
  auto pick = [&](int lo, int hi) {
    return std::uniform_int_distribution<int>(lo, hi)(rng);
  };
  for (int i = 0; i < 10000; ++i) {
    std::vector<std::uint64_t> times(pick(0, 12));
    for (auto &t : times)
      t = pick(0, 9) == 0 ? UNDEF_TIMESTAMP : pick(0, 20);
    const auto events = make_events(times);
    const std::uint64_t start = pick(0, 20);
    const std::uint64_t end = start + pick(0, 8);
    const std::size_t block_size = pick(1, 5);

    const Ordinals slow = query_linear(events, start, end);
    const Ordinals fast =
        BlockIndex(events, block_size).query(start, end).ordinals;
    if (slow != fast) {
      std::cout << "FAILED: random case " << i << ", window [" << start << ", "
                << end << "), block size " << block_size << ", times:";
      for (auto t : times) {
        t == UNDEF_TIMESTAMP ? std::cout << " undef" : std::cout << " " << t;
      }
      std::cout << "\n";
      failures++;
      return;
    }
  }
}

void test_zero_block_size() {
  const auto events = make_events({1, 2, 3});
  bool threw = false;
  try {
    BlockIndex index(events, 0);
  } catch (const std::invalid_argument &) {
    threw = true;
  }
  check(threw, "block skipping: rejects a block size of 0");
}

int main() {
  hand_example();
  test_random();
  test_zero_block_size();
  return failures == 0 ? 0 : 1;
}
