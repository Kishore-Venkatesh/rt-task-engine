#include "worker.hpp"
#include "blockingqueue.hpp"
#include <chrono>
#include <thread>
#include <iostream>

int main() {
    // Worker
    {
        rtengine::Worker w;
        w.start();
        std::this_thread::sleep_for(std::chrono::seconds(2));
        w.start(); // should NOT create new thread
        std::this_thread::sleep_for(std::chrono::seconds(2));
        w.stop();
    }

    // Blocking Queue
    {
        rtengine::BlockingQueue<int> q;
        // push operation
        try
        {
            q.push(10);
        }
        catch(...)
        {
            std::cout << "Shutdown triggered" << std::endl;
        }

        // pop operation
        try
        {
            int val = q.pop();
            std::cout <<"Value from pop: " << val << std::endl;
        }
        catch(...)
        {
            std::cout << "Shutdown triggered" << std::endl;
        }

        // try_pop operation
        int item{};
        if(q.try_pop(item))
            std::cout << "Item from try_out: " << item << std::endl;
        else
            std::cout << "BlockingQueue is empty" << std::endl;

        try
        {
            q.push(25);
        }
        catch(...)
        {
            std::cout << "Shutdown triggered" << std::endl;
        }

        if(q.try_pop(item))
            std::cout << "Item from try_out: " << item << std::endl;
        else
            std::cout << "BlockingQueue is empty" << std::endl;

        // shutdown
        q.push(31);
        q.shutdown();

        try
        {
            q.push(27);
        }
        catch(...)
        {
            std::cout << "Shutdown triggered hence push failed" << std::endl;
        }

        try
        {
            int val = q.pop();
            std::cout <<"Value from pop: " << val << std::endl;
        }
        catch(...)
        {
            std::cout << "Shutdown triggered" << std::endl;
        }

        try
        {
            int val = q.pop();
            std::cout <<"Value from pop: " << val << std::endl;
        }
        catch(...)
        {
            std::cout << "Shutdown triggered and queue is empty hence pop failed" << std::endl;
        }
    }

    return 0;
}
