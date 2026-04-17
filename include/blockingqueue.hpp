#pragma once

#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>

namespace rtengine
{

template <typename T>
class BlockingQueue
{
    public:
        BlockingQueue() = default;
        ~BlockingQueue() = default;

        BlockingQueue(const BlockingQueue&) = delete;
        BlockingQueue& operator=(const BlockingQueue&) = delete;

        BlockingQueue(BlockingQueue&&) = delete;
        BlockingQueue& operator=(BlockingQueue&&) = delete;

        void push(T item);
        T pop();
        bool try_pop(T& out);
        void shutdown();

    private:
        std::queue<T> queue_;
        std::mutex mtx_;
        std::condition_variable cv_;
        bool shutdown_{false};
};
    
} // namespace rtengine
