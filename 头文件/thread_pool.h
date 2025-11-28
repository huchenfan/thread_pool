#ifndef THREAD_POOL_THREAD_POOL_H
#define THREAD_POOL_THREAD_POOL_H
#include <vector>
#include <queue>
#include <memory>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <functional>

// 任务抽象基类
// 用户可以自定义任意任务类型， 从Task继承，重写run方法，实现自定义任务处理
class Task {
public:
    virtual void run() = 0;
private:
};

// 线程池支持测模式
enum PoolMode {
    MODE_FIXED,    // 线程数量固定
    NODE_CACHED    // 线程数量可动态变化
};

// 线程类型
class Thread {
public:
    using ThreadFunc = std::function<void()>;  // 线程函数对象类型
    // 线程构造函数
    Thread(ThreadFunc func);
    // 线程析构函数
    ~Thread();
    // 启动线程
    void start();
private:
    ThreadFunc threadFunc_;  // 线程池创建线程时传入的线程函数
};

// 线程池类型
class ThreadPool {
public:
    // 线程池构造函数
    ThreadPool();

    // 线程池析构函数
    ~ThreadPool();

    // 开启线程池
    void start(int initThreadSize = 4);

    // 设置线程池的工作模式
    void setMode(PoolMode poolMode);

    // 设置线程池任务队列数量上限阈值
    void setTaskQueMaxThreshold(int threshold);

    // 给线程池提交任务
    void submitTask(std::shared_ptr<Task> sp);  // 为什么要用 shared_ptr<Task> ?  [1]

    ThreadPool(const ThreadPool&) = delete;   // 防止用户对线程池进行拷贝构造   为什么要禁止用户对线程池进行拷贝构造和赋值 ? [4]
    ThreadPool& operator=(const ThreadPool&) = delete;  // 防止用户对线程池进行赋值
private:
    // 定义线程函数
    void threadFunc();

private:
    std::vector<Thread*> threadList_;  // 线程列表
    int initThreadSize_;  // 初始线程个数

    std::queue<std::shared_ptr<Task>> taskQue_;  // 任务队列， 为什么要用 shared_ptr<Task> ?  [1]
    std::atomic_int taskSize_;  // 任务个数  为什么要用 atomic_int ? [2]
    int taskQueMaxThreshold_;  // 任务队列数量上限阈值

    std::mutex taskQueMtx_;  // 保证任务队列的线程安全
    std::condition_variable notFull_;  // 表示任务队列不满   谁和谁进行线程通信 ? [3]
    std::condition_variable notEmpty_;  // 表示任务队列不空

    PoolMode poolMode_;  // 当前线程池的工作模式
};


#endif //THREAD_POOL_THREAD_POOL_H
