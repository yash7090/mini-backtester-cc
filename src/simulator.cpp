#include "simulator.hpp"

Simulator::Simulator(std::int64_t cash, Params params)
    : cash_(cash), params_(params) {}

void Simulator::on_event(const Event &event) {
  if (pending_ != Order::None) {
    if (pending_ == Order::Buy) {
      position_++;
      cash_ -= event.ask_px;
    } else {
      cash_ += event.bid_px;
      position_--;
    }
    pending_ = Order::None;
  }
  if (position_ == 0) {
    if (event.ask_px <= params_.buy_at) {
      pending_ = Order::Buy;
    }
  } else {
    if (params_.sell_at <= event.bid_px) {
      pending_ = Order::Sell;
    }
  }
}

void Simulator::finish() { pending_ = Order::None; }

std::int64_t Simulator::cash() const { return cash_; }

std::int64_t Simulator::position() const { return position_; }

Order Simulator::pending() const { return pending_; }
