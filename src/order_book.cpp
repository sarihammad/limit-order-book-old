#include "order_book.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>

namespace lob {

Order::OrderId OrderBook::addOrder(Order order) {
    auto order_ptr = std::make_shared<Order>(std::move(order));
    Order::OrderId order_id = order_ptr->getId();

    if (order_ptr->getType() == OrderType::MARKET) {
        auto trades = matchOrder(*order_ptr);
        for (const auto& trade : trades) {
            std::cout << trade.toString() << std::endl;
        }
    } else {
        auto trades = matchOrder(*order_ptr);
        for (const auto& trade : trades) {
            std::cout << trade.toString() << std::endl;
        }
        
        if (!order_ptr->isFilled()) {
            addOrderToBook(order_ptr);
            orders_[order_id] = order_ptr;
        }
    }

    return order_id;
}

bool OrderBook::cancelOrder(Order::OrderId order_id) {
    auto it = orders_.find(order_id);
    if (it == orders_.end()) {
        return false;
    }

    removeOrder(it->second);
    orders_.erase(it);
    return true;
}

bool OrderBook::modifyOrder(Order::OrderId order_id, 
                          Order::Quantity new_quantity,
                          Order::Price new_price) {
    if (!cancelOrder(order_id)) {
        return false;
    }

    auto order = Order::createLimitOrder(
        OrderSide::BUY,  // We'll update this based on the original order
        new_quantity,
        new_price
    );
    addOrder(std::move(order));
    return true;
}

std::vector<Trade> OrderBook::processMarketOrder(OrderSide side, 
                                               Order::Quantity quantity) {
    auto order = Order::createMarketOrder(side, quantity);
    return matchOrder(order);
}

std::optional<Order::Price> OrderBook::getBestBid() const {
    if (bids_.empty()) {
        return std::nullopt;
    }
    return bids_.rbegin()->first;
}

std::optional<Order::Price> OrderBook::getBestAsk() const {
    if (asks_.empty()) {
        return std::nullopt;
    }
    return asks_.begin()->first;
}

Order::Price OrderBook::getMidPrice() const {
    auto best_bid = getBestBid();
    auto best_ask = getBestAsk();
    
    if (!best_bid || !best_ask) {
        throw std::runtime_error("Cannot calculate mid price without both bid and ask");
    }
    
    return (*best_bid + *best_ask) / 2.0;
}

Order::Price OrderBook::getSpread() const {
    auto best_bid = getBestBid();
    auto best_ask = getBestAsk();
    
    if (!best_bid || !best_ask) {
        throw std::runtime_error("Cannot calculate spread without both bid and ask");
    }
    
    return *best_ask - *best_bid;
}

std::size_t OrderBook::getOrderCount() const {
    return orders_.size();
}

bool OrderBook::isEmpty() const {
    return orders_.empty();
}

void OrderBook::display() const {
    std::cout << "\nOrder Book State:\n";
    std::cout << "================\n\n";
    
    std::cout << "Asks (Sell Orders):\n";
    std::cout << "-------------------\n";
    for (auto it = asks_.rbegin(); it != asks_.rend(); ++it) {
        Order::Quantity total_quantity = 0;
        for (const auto& order : it->second) {
            total_quantity += order->getRemainingQuantity();
        }
        std::cout << std::fixed << std::setprecision(2) 
                  << "Price: $" << it->first 
                  << " | Quantity: " << total_quantity << "\n";
    }
    
    std::cout << "\nBids (Buy Orders):\n";
    std::cout << "------------------\n";
    for (auto it = bids_.rbegin(); it != bids_.rend(); ++it) {
        Order::Quantity total_quantity = 0;
        for (const auto& order : it->second) {
            total_quantity += order->getRemainingQuantity();
        }
        std::cout << std::fixed << std::setprecision(2) 
                  << "Price: $" << it->first 
                  << " | Quantity: " << total_quantity << "\n";
    }
    std::cout << std::endl;
}

std::vector<Trade> OrderBook::matchOrder(const Order& order) {
    std::vector<Trade> trades;
    
    auto& opposite_side = (order.getSide() == OrderSide::BUY) ? asks_ : bids_;
    Order::Quantity remaining_quantity = order.getQuantity();
    
    while (remaining_quantity > 0 && !opposite_side.empty()) {
        auto it = (order.getSide() == OrderSide::BUY) 
            ? opposite_side.begin() 
            : opposite_side.rbegin();
            
        if (order.getType() == OrderType::LIMIT &&
            !canMatch(order.getPrice(), it->first)) {
            break;
        }
        
        auto& orders_at_level = it->second;
        while (!orders_at_level.empty() && remaining_quantity > 0) {
            auto& matching_order = orders_at_level.front();
            
            auto match_quantity = std::min(
                remaining_quantity,
                matching_order->getRemainingQuantity()
            );
            
            trades.emplace_back(
                order.getSide() == OrderSide::BUY ? order.getId() : matching_order->getId(),
                order.getSide() == OrderSide::SELL ? order.getId() : matching_order->getId(),
                match_quantity,
                it->first
            );
            
            remaining_quantity -= match_quantity;
            matching_order->decreaseQuantity(match_quantity);
            
            if (matching_order->isFilled()) {
                orders_at_level.pop_front();
                orders_.erase(matching_order->getId());
            }
        }
        
        if (orders_at_level.empty()) {
            if (order.getSide() == OrderSide::BUY) {
                opposite_side.erase(it->first);
            } else {
                opposite_side.erase(std::next(it).base());
            }
        }
    }
    
    return trades;
}

void OrderBook::removeOrder(const OrderPtr& order) {
    auto& side = (order->getSide() == OrderSide::BUY) ? bids_ : asks_;
    auto price_level = side.find(order->getPrice());
    
    if (price_level != side.end()) {
        auto& orders = price_level->second;
        orders.erase(
            std::remove_if(
                orders.begin(),
                orders.end(),
                [&](const OrderPtr& o) { return o->getId() == order->getId(); }
            ),
            orders.end()
        );
        
        if (orders.empty()) {
            side.erase(price_level);
        }
    }
}

void OrderBook::addOrderToBook(const OrderPtr& order) {
    auto& side = (order->getSide() == OrderSide::BUY) ? bids_ : asks_;
    side[order->getPrice()].push_back(order);
}

bool OrderBook::canMatch(Order::Price bid_price, Order::Price ask_price) {
    return bid_price >= ask_price;
}

} // namespace lob 