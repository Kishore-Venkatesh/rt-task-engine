#pragma once

#include <thread>
#include <atomic>

namespace rtengine
{

class Worker
{
    public:
        Worker() = default;
        ~Worker();

        Worker(const Worker&) = delete;
        Worker& operator=(const Worker&) = delete;

        Worker(Worker&&) = delete;
        Worker& operator=(Worker&&) = delete;

        void start();
        void stop();

    private:
        void run();

        std::thread worker_;
        std::atomic<bool> running_{false};
};

} // namespace rtengine