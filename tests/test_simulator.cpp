#include "simulator.hpp"
#include <iostream>
#include <vector>

int failures = 0;

void check(bool ok, const char *what) {
  if (!ok) {
    std::cout << "FAILED: " << what << "\n";
    ++failures;
  }
}

Simulator run(const std::vector<Event> &events) {
  Simulator sim(1000, Params{100, 102});
  for (const Event &e : events)
    sim.on_event(e);
  sim.finish();
  return sim;
}

int main() {
  const std::vector<Event> all = {
      {1, 98, 99}, {2, 99, 100}, {3, 102, 103}, {4, 101, 102}};

  Simulator full = run(all);
  check(full.cash() == 1001, "full window: cash is 1001");
  check(full.position() == 0, "full window: flat");

  Simulator cut = run({all[0], all[1], all[2]});
  check(cut.cash() == 900, "cut window: cash is 900");
  check(cut.position() == 1, "cut window: holds 1 share");
  check(cut.pending() == Order::None, "cut window: sell expired");

  Simulator empty = run({});
  check(empty.cash() == 1000, "empty window: cash unchanged");
  check(empty.position() == 0, "empty window: flat");

  Simulator no_buy(1000, Params{100, 102});
  no_buy.on_event({1, 99, 101});
  check(no_buy.pending() == Order::None,
        "does not buy when only the bid is low");

  Simulator no_sell(1000, Params{100, 102});
  no_sell.on_event({1, 98, 99});
  no_sell.on_event({2, 99, 100});
  no_sell.on_event({3, 101, 103});
  check(no_sell.pending() == Order::None,
        "does not sell when only the ask is high");
  return failures == 0 ? 0 : 1;
}
