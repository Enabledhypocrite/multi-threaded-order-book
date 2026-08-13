#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include "Order.h"
#include "OrderBook.h"
#include "ThreadSafeQueue.h"

// 1. CONSUMER WORKER: Matching engine thread pulling from shared queue
void matching_engine_worker(ThreadSafeQueue<Order>& queue, OrderBook& book, int total_orders) {
    int processed_count = 0;

    while (processed_count < total_orders) {
        Order order;
        // Sleeps if queue is empty (0% CPU); wakes up instantly when an order arrives
        queue.pop(order);

        // Process order inside core OrderBook engine
        book.add_order(order);
        processed_count++;
    }
}

// 2. PRODUCER THREAD: Simulates market participants submitting orders concurrently
void trader_producer(ThreadSafeQueue<Order>& queue, const std::vector<Order>& orders) {
    for (const auto& order : orders) {
        // Simulate real-world network latency (50 ms) between order placements
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        queue.push(order);
    }
}

int main() {
    std::cout << "=== Starting Multi-Threaded Matching Engine ===\n\n";

    OrderBook book;
    ThreadSafeQueue<Order> order_queue;

    // Sample Orders for Trader 1 (Seller)
    std::vector<Order> seller_orders = {
        Order{ 1, Side::Sell, OrderType::Limit, 10100, 100, 1000 }, // Sell 100 @ $101.00
        Order{ 2, Side::Sell, OrderType::Limit, 10050, 50,  1001 }  // Sell 50 @ $100.50
    };

    // Sample Orders for Trader 2 (Buyer)
    std::vector<Order> buyer_orders = {
        Order{ 3, Side::Buy, OrderType::Limit, 10100, 120, 1002 }, // Buy 120 @ $101.00 (Crosses!)
        Order{ 4, Side::Buy, OrderType::Limit, 10000, 40,  1003 }  // Buy 40 @ $100.00
    };

    int total_expected_orders = static_cast<int>(seller_orders.size() + buyer_orders.size());

    // Spin up Consumer (Matching Engine) worker thread
    std::thread worker_thread(matching_engine_worker, std::ref(order_queue), std::ref(book), total_expected_orders);

    // Spin up two Producer threads simultaneously
    std::thread seller_thread(trader_producer, std::ref(order_queue), seller_orders);
    std::thread buyer_thread(trader_producer, std::ref(order_queue), buyer_orders);

    // Wait for all threads to finish execution cleanly
    seller_thread.join();
    buyer_thread.join();
    worker_thread.join();

    std::cout << "\n=== All threads finished execution cleanly! ===\n";

    return 0;
}