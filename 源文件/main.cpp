#include <iostream>
#include <thread>
#include <chrono>
#include "../头文件/thread_pool.h"

int main()
{
    ThreadPool pool;
    pool.start(4);

    std::this_thread::sleep_for(std::chrono::seconds(1));
}
