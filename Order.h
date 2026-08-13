#pragma once
#include <cstdint>

// Enums for type safety (prevents invalid states)
enum class Side {
    Buy,
    Sell
};

enum class OrderType {
    Limit,
    Market
};

// Represents a single order in memory
struct Order {
    uint64_t id;         // Unique ID for O(1) cancellations
    Side side;           // Buy or Sell
    OrderType type;      // Limit or Market
    uint64_t price;      // Price in fixed-point cents ($10.50 -> 1050)
    uint32_t quantity;   // Shares remaining
    uint64_t timestamp;  // Timestamp for price-time priority
};