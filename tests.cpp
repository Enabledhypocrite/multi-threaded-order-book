#include <gtest/gtest.h>
#include "OrderBook.h"
#include "ThreadSafeQueue.h"

// ----------------------------------------------------
// TEST 1: Order Cancellation Logic
// ----------------------------------------------------
TEST(OrderBookTest, CancelExistingOrder) {
    OrderBook book;
    Order buy_order{ 1, Side::Buy, OrderType::Limit, 10000, 50, 1000 };
    book.add_order(buy_order);

    // Order #1 exists, so cancellation should return true
    EXPECT_TRUE(book.cancel_order(1));

    // Order #1 is already gone, second cancellation should return false
    EXPECT_FALSE(book.cancel_order(1));
}

TEST(OrderBookTest, CancelNonExistentOrder) {
    OrderBook book;
    // Order #999 was never added
    EXPECT_FALSE(book.cancel_order(999));
}

// ----------------------------------------------------
// TEST 2: Trade Execution & Partial Fills
// ----------------------------------------------------
TEST(OrderBookTest, PartialAndFullFill) {
    OrderBook book;

    // Sell Order #1: 100 shares @ $100.00
    book.add_order(Order{ 1, Side::Sell, OrderType::Limit, 10000, 100, 1000 });

    // Buy Order #2: 40 shares @ $100.00 (Partial fill against #1)
    book.add_order(Order{ 2, Side::Buy, OrderType::Limit, 10000, 40, 1001 });

    // Order #1 had 100 - 40 = 60 shares remaining, so it still rests in the book
    EXPECT_TRUE(book.cancel_order(1));

    // Order #2 was 100% filled, so it should NO LONGER exist in the book
    EXPECT_FALSE(book.cancel_order(2));
}

// ----------------------------------------------------
// TEST 3: Thread-Safe Queue Operations
// ----------------------------------------------------
TEST(ThreadSafeQueueTest, PushAndPop) {
    ThreadSafeQueue<Order> queue;
    Order sample_order{ 101, Side::Buy, OrderType::Limit, 10500, 10, 1000 };

    queue.push(sample_order);
    EXPECT_FALSE(queue.empty());

    Order popped_order;
    queue.pop(popped_order);

    EXPECT_EQ(popped_order.id, 101);
    EXPECT_EQ(popped_order.price, 10500);
    EXPECT_TRUE(queue.empty());
}