#include "OrderBook.h"
#include <iostream>
#include <algorithm> // For std::min

// ----------------------------------------------------
// 1. ADD ORDER
// ----------------------------------------------------
void OrderBook::add_order(Order order) {
    // Step A: Store the order in the book first
    if (order.side == Side::Buy) {
        bids[order.price].push_back(order);
        auto list_it = std::prev(bids[order.price].end());
        order_lookup[order.id] = OrderLocation{ order.price, Side::Buy, list_it };
    }
    else {
        asks[order.price].push_back(order);
        auto list_it = std::prev(asks[order.price].end());
        order_lookup[order.id] = OrderLocation{ order.price, Side::Sell, list_it };
    }

    // Step B: Now that the order is in the book, run the matching engine!
    match();

    // Step C: Market orders should not rest in the book if unfulfilled
    if (order.type == OrderType::Market) {
        cancel_order(order.id);
    }
}

// ----------------------------------------------------
// 2. CANCEL ORDER (O(1) Instant Removal)
// ----------------------------------------------------
bool OrderBook::cancel_order(uint64_t order_id) {
    auto it = order_lookup.find(order_id);
    if (it == order_lookup.end()) {
        return false; // Order ID not found
    }

    const OrderLocation& location = it->second;

    if (location.side == Side::Buy) {
        bids[location.price].erase(location.list_iterator);
        if (bids[location.price].empty()) {
            bids.erase(location.price);
        }
    }
    else {
        asks[location.price].erase(location.list_iterator);
        if (asks[location.price].empty()) {
            asks.erase(location.price);
        }
    }

    order_lookup.erase(it);
    return true;
}

// ----------------------------------------------------
// 3. MATCH (Core Matching Engine Logic)
// ----------------------------------------------------
void OrderBook::match() {
    while (!bids.empty() && !asks.empty()) {
        auto best_bid_it = bids.begin();
        auto best_ask_it = asks.begin();

        uint64_t highest_buy_price = best_bid_it->first;
        uint64_t lowest_sell_price = best_ask_it->first;

        // Stop matching if highest buy price < lowest sell price
        if (highest_buy_price < lowest_sell_price) {
            break;
        }

        auto& buy_list = best_bid_it->second;
        auto& sell_list = best_ask_it->second;

        Order& buy_order = buy_list.front();
        Order& sell_order = sell_list.front();

        uint32_t fill_quantity = std::min(buy_order.quantity, sell_order.quantity);

        buy_order.quantity -= fill_quantity;
        sell_order.quantity -= fill_quantity;

        std::cout << "[TRADE EXECUTED] " << fill_quantity << " shares @ $"
            << (lowest_sell_price / 100.0) << " (Buy Order #" << buy_order.id
            << " <-> Sell Order #" << sell_order.id << ")\n";

        // Remove fully filled Buy Order
        if (buy_order.quantity == 0) {
            order_lookup.erase(buy_order.id);
            buy_list.pop_front();
            if (buy_list.empty()) {
                bids.erase(best_bid_it);
            }
        }

        // Remove fully filled Sell Order
        if (sell_order.quantity == 0) {
            order_lookup.erase(sell_order.id);
            sell_list.pop_front();
            if (sell_list.empty()) {
                asks.erase(best_ask_it);
            }
        }
    }
}