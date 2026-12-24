#include "pnl.hpp"

std::int64_t pnl(std::int64_t buy_price, std::int64_t sell_price){
    return sell_price - buy_price;
}