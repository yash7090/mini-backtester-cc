#pragma once
#include <cstdint>

struct Event {
  std::uint64_t ts_resc;
  std::int64_t bid_px;
  std::int64_t ask_px;
};

struct Params {
  std::int64_t buy_at;
  std::int64_t sell_at;
};

enum class Order { None, Buy, Sell };

class Simulator {
public:
  Simulator(std::int64_t cash, Params params);
  void on_event(const Event &event);
  void finish();
  std::int64_t cash() const;
  std::int64_t position() const;
  Order pending() const;

private:
  std::int64_t cash_;
  std::int64_t position_ = 0;
  Order pending_ = Order::None;
  Params params_;
};
