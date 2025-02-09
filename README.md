# Limit Order Book Simulator

A high-performance C++ implementation of a limit order book simulator that models a financial exchange's order matching system.

## Features

- Real-time order book management with price-time priority
- Support for limit orders, market orders, and order cancellations
- Efficient matching engine for trade execution
- Live order book display and trade reporting
- Thread-safe order processing (optional)

## Requirements

- C++17 or later
- CMake 3.15 or later
- Modern C++ compiler (GCC, Clang, or MSVC)

## Building the Project

```bash
mkdir build
cd build
cmake ..
make
```

## Project Structure

```
.
├── include/            # Header files
│   ├── order.hpp      # Order class definition
│   ├── order_book.hpp # OrderBook class definition
│   └── trade.hpp      # Trade class definition
├── src/               # Source files
│   ├── order.cpp
│   ├── order_book.cpp
│   └── main.cpp
├── tests/             # Unit tests
├── CMakeLists.txt     # CMake configuration
└── README.md          # This file
```

## Usage

After building, run the simulator:

```bash
./limit_order_book
```

## Example

```cpp
// Create an order book
OrderBook book;

// Place orders
book.addOrder(Order::createLimitOrder(OrderSide::BUY, 100, 10.5));  // Buy 100 shares at $10.50
book.addOrder(Order::createLimitOrder(OrderSide::SELL, 50, 10.5));  // Sell 50 shares at $10.50

// View order book state
book.display();
```

## License

MIT License 