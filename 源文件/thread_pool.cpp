#include "../头文件/thread_pool.h"
#include <functional>
#include <thread>
#include <iostream>
const int TASK_MAX_THRESHOLD = 1024;

// 线程池构造函数
ThreadPool::ThreadPool()
    : initThreadSize_(0)
    , taskSize_(0)
    , taskQueMaxThreshold_(TASK_MAX_THRESHOLD)
    , poolMode_(PoolMode::MODE_FIXED)
{}

// 线程池析构函数
ThreadPool::~ThreadPool()
{}

// 开启线程池
void ThreadPool::start(int initThreadSize)
{
    // 记录初始线程个数
    initThreadSize_ = initThreadSize;
    // 创建线程对象
    for(int i = 0; i < initThreadSize; i++)
    {
        // 创建线程对象的时候，将【线程池中的（线程函数）】传给 线程对象
        threadList_.emplace_back(new Thread(std::bind(&ThreadPool::threadFunc, this)));  // 这是什么操作?  【1】
    }
    // 启动线程
    for(int i = 0; i < initThreadSize_; i++) {
        threadList_[i]->start();  // 需要去执行一个线程函数
    }
}

// 定义线程函数   线程池里的所有线程从线程池里面 消费任务
void ThreadPool:: threadFunc()
{
    std::cout << "begin threadFunc tid:" << std::this_thread::get_id()  << std::endl;
    std::cout << "end threadFunc tid:" << std::this_thread::get_id()  << std::endl;
}

// 设置线程池的工作模式
void ThreadPool::setMode(PoolMode poolMode)
{
    poolMode_ = poolMode;
}

// 设置线程池任务队列数量上限阈值
void ThreadPool::setTaskQueMaxThreshold(int threshold)
{
    taskQueMaxThreshold_ = threshold;
}

// 给线程池提交任务     用户调用该接口， 传入任务对象， 生产任务
void ThreadPool::submitTask(std::shared_ptr<Task> sp)
{

}

// =================== Thread对象方法 =======================//
// 线程构造函数
Thread:: Thread(ThreadFunc func)
    : threadFunc_(func)
{

}
// 线程析构函数
Thread::~Thread()
{}
// 启动线程
void Thread::start()
{
    // 用C++11里的线程类 创建一个【真·线程】来执行线程函数
    std::thread t(threadFunc_);  // C++11来说 线程对象t 和线程函数对象 threadFunc_
    t.detach();  // 设置分离线程  为什么要设置成分离线程？ 【2】
}