#pragma once
#pragma once

#include <cstdint>
#include <map>
#include <list>
#include <unordered_map>
#include <functional>
#include "Order.h"

class OrderBook {
private:
    // Layer 2: Alias for the queue of orders at a single price level
    using OrderList = std::list<Order>;

    // Layer 3: Bids and Asks maps
    // Bids (Buy orders): Sorted descending (highest price first)
    std::map<uint64_t, OrderList, std::greater<uint64_t>> bids;

    // Asks (Sell orders): Sorted ascending (lowest price first)
    std::map<uint64_t, OrderList, std::less<uint64_t>> asks;

    // Layer 4: Fast lookup structure for O(1) cancellations
    struct OrderLocation {
        uint64_t price;
        Side side;
        OrderList::iterator list_iterator; // Direct pointer inside std::list
    };

    // Maps unique order ID -> exact location in memory
    std::unordered_map<uint64_t, OrderLocation> order_lookup;

public:
    OrderBook() = default;

    // Public API for our Exchange
    void add_order(Order order);
    bool cancel_order(uint64_t order_id);

private:
    // Internal helper function to execute matches when prices overlap
    void match();
};
