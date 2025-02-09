#pragma once

#include <cstdint>
#include <string>
#include <chrono>

namespace lob {

enum class OrderSide {
    BUY,
    SELL
};

enum class OrderType {
    LIMIT,
    MARKET
};

class Order {
public:
    using OrderId = std::uint64_t;
    using TimePoint = std::chrono::system_clock::time_point;
    using Price = double;
    using Quantity = std::uint32_t;

    // Factory methods for creating orders
    static Order createLimitOrder(OrderSide side, Quantity quantity, Price price);
    static Order createMarketOrder(OrderSide side, Quantity quantity);

    // Getters
    OrderId getId() const { return id_; }
    OrderSide getSide() const { return side_; }
    OrderType getType() const { return type_; }
    Price getPrice() const { return price_; }
    Quantity getQuantity() const { return quantity_; }
    Quantity getRemainingQuantity() const { return remaining_quantity_; }
    TimePoint getTimestamp() const { return timestamp_; }

    // Modifiers
    void decreaseQuantity(Quantity executed_quantity);
    bool isFilled() const { return remaining_quantity_ == 0; }
    
    // Comparison operators for order book sorting
    bool operator<(const Order& other) const;
    bool operator>(const Order& other) const;

private:
    Order(OrderId id, OrderSide side, OrderType type, 
          Quantity quantity, Price price);

    OrderId id_;
    OrderSide side_;
    OrderType type_;
    Price price_;
    Quantity quantity_;
    Quantity remaining_quantity_;
    TimePoint timestamp_;

    static OrderId next_order_id_;
};

} // namespace lob 