#include "order_book.hpp"
#include <iostream>
#include <thread>
#include <chrono>

using namespace lob;
using namespace std::chrono_literals;

void printDivider() {
    std::cout << "\n----------------------------------------\n" << std::endl;
}

int main() {
    OrderBook book;
    
    std::cout << "Limit Order Book Simulator" << std::endl;
    printDivider();
    
    // Add some initial orders
    std::cout << "Adding initial orders..." << std::endl;
    
    // Buy orders
    book.addOrder(Order::createLimitOrder(OrderSide::BUY, 100, 10.00));
    book.addOrder(Order::createLimitOrder(OrderSide::BUY, 200, 9.95));
    book.addOrder(Order::createLimitOrder(OrderSide::BUY, 300, 9.90));
    
    // Sell orders
    book.addOrder(Order::createLimitOrder(OrderSide::SELL, 150, 10.10));
    book.addOrder(Order::createLimitOrder(OrderSide::SELL, 250, 10.15));
    book.addOrder(Order::createLimitOrder(OrderSide::SELL, 350, 10.20));
    
    printDivider();
    std::cout << "Initial order book state:" << std::endl;
    book.display();
    
    // Demonstrate market order matching
    printDivider();
    std::cout << "Processing market buy order for 200 shares..." << std::endl;
    auto trades = book.processMarketOrder(OrderSide::BUY, 200);
    
    std::cout << "\nResulting trades:" << std::endl;
    for (const auto& trade : trades) {
        std::cout << trade.toString() << std::endl;
    }
    
    printDivider();
    std::cout << "Order book state after market order:" << std::endl;
    book.display();
    
    // Show some order book statistics
    printDivider();
    std::cout << "Order Book Statistics:" << std::endl;
    
    if (auto best_bid = book.getBestBid()) {
        std::cout << "Best Bid: $" << std::fixed << std::setprecision(2) 
                  << *best_bid << std::endl;
    }
    
    if (auto best_ask = book.getBestAsk()) {
        std::cout << "Best Ask: $" << std::fixed << std::setprecision(2) 
                  << *best_ask << std::endl;
    }
    
    try {
        std::cout << "Spread: $" << std::fixed << std::setprecision(2) 
                  << book.getSpread() << std::endl;
        std::cout << "Mid Price: $" << std::fixed << std::setprecision(2) 
                  << book.getMidPrice() << std::endl;
    } catch (const std::runtime_error& e) {
        std::cout << "Cannot calculate spread/mid price: " << e.what() << std::endl;
    }
    
    std::cout << "Total Orders: " << book.getOrderCount() << std::endl;
    
    return 0;
} 