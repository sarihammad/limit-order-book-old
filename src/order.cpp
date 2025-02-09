#include "order.hpp"
#include <stdexcept>

namespace lob {

// Initialize static member
Order::OrderId Order::next_order_id_ = 1;

Order Order::createLimitOrder(OrderSide side, Quantity quantity, Price price) {
    if (price <= 0.0) {
        throw std::invalid_argument("Price must be positive");
    }
    if (quantity == 0) {
        throw std::invalid_argument("Quantity must be positive");
    }
    return Order(next_order_id_++, side, OrderType::LIMIT, quantity, price);
}

Order Order::createMarketOrder(OrderSide side, Quantity quantity) {
    if (quantity == 0) {
        throw std::invalid_argument("Quantity must be positive");
    }
    return Order(next_order_id_++, side, OrderType::MARKET, quantity, 0.0);
}

Order::Order(OrderId id, OrderSide side, OrderType type, 
             Quantity quantity, Price price)
    : id_(id)
    , side_(side)
    , type_(type)
    , price_(price)
    , quantity_(quantity)
    , remaining_quantity_(quantity)
    , timestamp_(std::chrono::system_clock::now())
{}

void Order::decreaseQuantity(Quantity executed_quantity) {
    if (executed_quantity > remaining_quantity_) {
        throw std::invalid_argument("Executed quantity exceeds remaining quantity");
    }
    remaining_quantity_ -= executed_quantity;
}

bool Order::operator<(const Order& other) const {
    if (price_ != other.price_) {
        return side_ == OrderSide::BUY ? price_ > other.price_ 
                                     : price_ < other.price_;
    }
    return timestamp_ < other.timestamp_;
}

bool Order::operator>(const Order& other) const {
    return other < *this;
}

} // namespace lob 