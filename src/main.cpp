#include "worker.hpp"
#include <chrono>
#include <thread>

int main() {
    rtengine::Worker w;

    w.start();
    std::this_thread::sleep_for(std::chrono::seconds(2));

    w.start(); // should NOT create new thread

    std::this_thread::sleep_for(std::chrono::seconds(2));

    w.stop();

    return 0;
}