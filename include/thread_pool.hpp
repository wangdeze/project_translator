#ifndef TRANSLATOR_THREAD_POOL_HPP
#define TRANSLATOR_THREAD_POOL_HPP

#include <atomic>
#include <condition_variable>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

namespace Translator
{
    class ThreadPool {
       public:
        explicit ThreadPool(size_t threads) : stop_flag_(false), active_tasks_(0) {
            for (size_t i = 0; i < threads; ++i) {
                workers_.emplace_back([this] {
                    while (true) {
                        Task task;
                        {
                            std::unique_lock<std::mutex> lock(queue_mutex_);
                            cond_.wait(lock, [this] { return stop_flag_ || !tasks_.empty(); });

                            if (stop_flag_ && tasks_.empty()) return;

                            task = std::move(tasks_.front());
                            tasks_.pop();
                            ++active_tasks_;
                        }

                        try {
                            task();
                        }
                        catch (...) {
                            // swallow task exceptions
                        }

                        {
                            std::unique_lock<std::mutex> lock(queue_mutex_);
                            --active_tasks_;
                            if (tasks_.empty() && active_tasks_ == 0) {
                                done_cond_.notify_all();
                            }
                        }
                    }
                });
            }
        }

        ThreadPool(const ThreadPool &) = delete;
        ThreadPool &operator=(const ThreadPool &) = delete;

        ~ThreadPool() {
            {
                std::unique_lock<std::mutex> lock(queue_mutex_);
                stop_flag_ = true;
            }
            cond_.notify_all();
            for (auto &worker : workers_) {
                if (worker.joinable()) {
                    worker.join();
                }
            }
        }

        template <class F, class... Args>
        auto enqueue(F &&f, Args &&...args)
            -> std::future<typename std::invoke_result<F, Args...>::type> {
            using return_type = typename std::invoke_result<F, Args...>::type;

            auto task_ptr = std::make_shared<std::packaged_task<return_type()>>(
                std::bind(std::forward<F>(f), std::forward<Args>(args)...));

            {
                std::unique_lock<std::mutex> lock(queue_mutex_);
                if (stop_flag_) {
                    throw std::runtime_error("enqueue on stopped ThreadPool");
                }

                tasks_.emplace([task_ptr]() { (*task_ptr)(); });
            }

            cond_.notify_one();
            return task_ptr->get_future();
        }

        void wait() {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            done_cond_.wait(lock, [this] { return tasks_.empty() && active_tasks_ == 0; });
        }

        size_t pendingTaskCount() const {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            return tasks_.size();
        }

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
#endif  // TRANSLATOR_THREAD_POOL_HPP