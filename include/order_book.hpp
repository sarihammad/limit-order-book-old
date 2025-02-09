#pragma once

#include "order.hpp"
#include "trade.hpp"
#include <map>
#include <deque>
#include <memory>
#include <optional>
#include <vector>

namespace lob {

class OrderBook {
public:
    OrderBook() = default;
    ~OrderBook() = default;

    // Prevent copying
    OrderBook(const OrderBook&) = delete;
    OrderBook& operator=(const OrderBook&) = delete;

    // Allow moving
    OrderBook(OrderBook&&) = default;
    OrderBook& operator=(OrderBook&&) = default;

    // Order management
    Order::OrderId addOrder(Order order);
    bool cancelOrder(Order::OrderId order_id);
    bool modifyOrder(Order::OrderId order_id, Order::Quantity new_quantity, Order::Price new_price);

    // Market operations
    std::vector<Trade> processMarketOrder(OrderSide side, Order::Quantity quantity);
    std::optional<Order::Price> getBestBid() const;
    std::optional<Order::Price> getBestAsk() const;
    Order::Price getMidPrice() const;
    Order::Price getSpread() const;

    // Book information
    std::size_t getOrderCount() const;
    bool isEmpty() const;
    void display() const;

private:
    using OrderPtr = std::shared_ptr<Order>;
    using OrderQueue = std::deque<OrderPtr>;
    using PriceLevel = std::map<Order::Price, OrderQueue>;

    // Price levels for bids (descending) and asks (ascending)
    PriceLevel bids_;
    PriceLevel asks_;

    // Order ID to order pointer mapping for quick lookups
    std::map<Order::OrderId, OrderPtr> orders_;

    // Internal matching engine methods
    std::vector<Trade> matchOrder(const Order& order);
    void removeOrder(const OrderPtr& order);
    void addOrderToBook(const OrderPtr& order);

    // Helper methods
    static bool canMatch(Order::Price bid_price, Order::Price ask_price);
    void processQueue(OrderQueue& queue, Order::OrderId order_id);
};

} // namespace lob 