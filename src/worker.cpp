#include "worker.hpp"
#include <thread>
#include <atomic>
#include <iostream>
#include <chrono>

namespace rtengine
{

    Worker::~Worker()
    {
        stop();
    }

    void Worker::start()
    {
        bool expected = false;
        if(!running_.compare_exchange_strong(expected, true))
            return;

        // defensive check
        if(worker_.joinable())
            worker_.join();
        
        worker_ = std::thread(&Worker::run, this);
    }

    void Worker::run()
    {
        while(running_.load(std::memory_order_acquire))
        {
            std::cout << "Working ....\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void Worker::stop()
    {
        running_.store(false, std::memory_order_release);

        if(worker_.joinable())
            worker_.join();
    }

} // namespace rtengine