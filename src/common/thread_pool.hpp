#ifndef TRANSLATOR_THREAD_POOL_HPP
#define TRANSLATOR_THREAD_POOL_HPP

#include <atomic>
#include <condition_variable>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <type_traits>
#include <vector>

namespace Translator
{
    class ThreadPool {
    public:
        explicit ThreadPool(size_t threads);
        ~ThreadPool();

        // 禁止拷贝构造和赋值
        ThreadPool(const ThreadPool&) = delete;
        ThreadPool& operator=(const ThreadPool&) = delete;

        template <class F, class... Args>
        auto enqueue(F&& f, Args&&... args)
            -> std::future<typename std::result_of<F(Args...)>::type>;

        void wait();
        size_t pendingTaskCount() const;
        bool allDone() const;

    private:
        using Task = std::function<void()>;

        std::vector<std::thread> workers_;
        std::queue<Task> tasks_;

        mutable std::mutex queue_mutex_;
        std::condition_variable cond_;
        std::condition_variable done_cond_;

        std::atomic<bool> stop_flag_;
        std::atomic<size_t> active_tasks_;
    };
}  // namespace Translator

#include "thread_pool_impl.inl"  // 模板函数放在后面 inline 文件中

#endif  // TRANSLATOR_THREAD_POOL_HPP