#pragma once

#include "order.hpp"
#include <chrono>

namespace lob {

class Trade {
public:
    using TradeId = std::uint64_t;
    using TimePoint = std::chrono::system_clock::time_point;

    Trade(Order::OrderId buyer_order_id,
          Order::OrderId seller_order_id,
          Order::Quantity quantity,
          Order::Price price);

    // Getters
    TradeId getId() const { return id_; }
    Order::OrderId getBuyerOrderId() const { return buyer_order_id_; }
    Order::OrderId getSellerOrderId() const { return seller_order_id_; }
    Order::Quantity getQuantity() const { return quantity_; }
    Order::Price getPrice() const { return price_; }
    TimePoint getTimestamp() const { return timestamp_; }

    // String representation for logging
    std::string toString() const;

private:
    TradeId id_;
    Order::OrderId buyer_order_id_;
    Order::OrderId seller_order_id_;
    Order::Quantity quantity_;
    Order::Price price_;
    TimePoint timestamp_;

    static TradeId next_trade_id_;
};

} // namespace lob 