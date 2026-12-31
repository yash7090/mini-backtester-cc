#include "sweep.hpp"
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

int failures = 0;

void check(bool ok, const char *what) {
  if (!ok) {
    std::cout << "FAILED: " << what << "\n";
    failures++;
  }
}

std::vector<Event> random_prices(std::size_t n) {
  std::mt19937 rng(42);
  std::uniform_int_distribution<int> step(-2, 2);
  std::vector<Event> events;
  std::int64_t bid = 100;
  for (std::size_t i = 0; i < n; i++) {
    bid += step(rng);
    if (bid < 50)
      bid = 50;
    if (bid > 150)
      bid = 150;
    events.push_back({i, bid, bid + 1});
  }
  return events;
}

int main() {
  const std::vector<Event> small = {
      {1, 98, 99}, {2, 99, 100}, {3, 102, 103}, {4, 101, 102}};
  check(run_one(small, {100, 102}) == RunResult{1001, 0},
        "run_one: four-quote example");

  const auto events = random_prices(20000);
  std::vector<Params> variants;
  for (int i = 0; i < 1000; i++) {
    variants.push_back({80 + i % 40, 85 + i / 25});
  }

  std::vector<RunResult> alone;
  for (const Params &p : variants)
    alone.push_back(run_one(events, p));

  for (std::size_t workers : {1, 2, 4, 8}) {
    const auto start = std::chrono::steady_clock::now();
    const auto together = run_sweep(events, variants, workers);
    const std::chrono::duration<double, std::milli> ms =
        std::chrono::steady_clock::now() - start;
    check(together == alone, "sweep: every variant matches its solo run");
    std::cout << workers << " workers: " << ms.count() << " ms\n";
  }
  check(run_sweep(events, {}, 4).empty(), "sweep: no variants, no results");
  return failures == 0 ? 0 : 1;
}
