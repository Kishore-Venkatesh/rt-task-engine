#pragma once

#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <stdexcept>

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

template <typename T>
void BlockingQueue<T>::push(T item)
{
    // lock starts
    {
        std::lock_guard<std::mutex> lock(mtx_);

        if(shutdown_)
            throw std::runtime_error("BlockingQueue shutdown");

        queue_.emplace(std::move(item));
    }
    // lock ends
    cv_.notify_one();
}

template <typename T>
T BlockingQueue<T>::pop()
{
    std::unique_lock<std::mutex> lock(mtx_);
    auto predicate = [this]{ return !queue_.empty() || shutdown_; };
    cv_.wait(lock, predicate);
    if(shutdown_ && queue_.empty())
        throw std::runtime_error("BlockingQueue shutdown");

    T item = std::move(queue_.front());
    queue_.pop();
    return item;
}

template <typename T>
bool BlockingQueue<T>::try_pop(T& out)
{
    std::lock_guard<std::mutex> lock(mtx_);
    if(queue_.empty())
        return false;

    out = std::move(queue_.front());
    queue_.pop();
    return true;
}

template <typename T>
void BlockingQueue<T>::shutdown()
{
    // lock starts
    {
        std::lock_guard<std::mutex> lock(mtx_);
        shutdown_ = true;
    }
    // lock ends
    cv_.notify_all();
}
    
} // namespace rtengine
