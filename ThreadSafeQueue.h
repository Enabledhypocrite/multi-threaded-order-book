#pragma once
#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>

template <typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue;
    mutable std::mutex mutex;
    std::condition_variable cond_var;

public:
    ThreadSafeQueue() = default;

    // 1. PUSH: Producer threads add orders here safely
    void push(T value) {
        {
            // Acquire lock before touching the queue
            std::lock_guard<std::mutex> lock(mutex);
            queue.push(value);
        } // Lock is automatically released here when 'lock' goes out of scope

        // Ring the buzzer to wake up the waiting matching engine thread
        cond_var.notify_one();
    }

    // 2. POP: Consumer worker thread pulls orders here safely
    void pop(T& value) {
        // Must use std::unique_lock because condition_variable requires it
        std::unique_lock<std::mutex> lock(mutex);

        // Sleep while the queue is empty (drops CPU usage to 0%)
        cond_var.wait(lock, [this]() { return !queue.empty(); });

        // Retrieve and remove the front item
        value = queue.front();
        queue.pop();
    } // Lock automatically released here when scope ends

    // 3. EMPTY: Safely check if queue has pending items
    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.empty();
    }
};