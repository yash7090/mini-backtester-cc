#include "sweep.hpp"
#include "bounded_queue.hpp"
#include <stdexcept>
#include <thread>

RunResult run_one(std::span<const Event> events, Params params) {
  Simulator sim(1000, params);
  for (const Event &e : events)
    sim.on_event(e);
  sim.finish();
  return {sim.cash(), sim.position()};
}

std::vector<RunResult> run_sweep(std::span<const Event> events,
                                 std::span<const Params> variants,
                                 std::size_t workers) {
  if (workers == 0) {
    throw std::invalid_argument("workers must be at least 1");
  }
  std::vector<RunResult> results(variants.size());
  BoundedQueue<std::size_t> jobs(64);
  std::vector<std::thread> pool;
  for (std::size_t p = 0; p < workers; p++) {
    pool.emplace_back([&] {
      while (auto item = jobs.pop()) {
        results[*item] = run_one(events, variants[*item]);
      }
    });
  }
  for (std::size_t i = 0; i < variants.size(); i++) {
    jobs.push(i);
  }
  jobs.close();
  for (auto &t : pool) {
    t.join();
  }
  return results;
}
