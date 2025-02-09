#include "trade.hpp"
#include <sstream>
#include <iomanip>

namespace lob {

// Initialize static member
Trade::TradeId Trade::next_trade_id_ = 1;

Trade::Trade(Order::OrderId buyer_order_id,
             Order::OrderId seller_order_id,
             Order::Quantity quantity,
             Order::Price price)
    : id_(next_trade_id_++)
    , buyer_order_id_(buyer_order_id)
    , seller_order_id_(seller_order_id)
    , quantity_(quantity)
    , price_(price)
    , timestamp_(std::chrono::system_clock::now())
{}

std::string Trade::toString() const {
    std::ostringstream oss;
    oss << "Trade " << id_ << ": "
        << "Buy Order " << buyer_order_id_ << " and "
        << "Sell Order " << seller_order_id_ << " matched. "
        << "Quantity: " << quantity_ << " @ $"
        << std::fixed << std::setprecision(2) << price_;
    return oss.str();
}

} // namespace lob 