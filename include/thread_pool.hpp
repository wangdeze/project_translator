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
        explicit ThreadPool(size_t threads) : stop_flag(false) {
            for (size_t i = 0; i < threads; ++i) {
                workers.emplace_back([this] {
                    while (true) {
                        Task task;
                        {
                            std::unique_lock<std::mutex> lock(queue_mutex);
                            cond.wait(lock, [this] { return stop_flag || !tasks.empty(); });

                            if (stop_flag && tasks.empty()) return;

                            task = std::move(tasks.front());
                            tasks.pop();
                        }
                        task();
                    }
                });
            }
        }

        // 禁止拷贝
        ThreadPool(const ThreadPool &) = delete;
        ThreadPool &operator=(const ThreadPool &) = delete;

        ~ThreadPool() {
            {
                std::unique_lock<std::mutex> lock(queue_mutex);
                stop_flag = true;
            }
            cond.notify_all();
            for (auto &w : workers) w.join();
        }

        // 添加任务，返回 future 可选
        template <class F, class... Args>
        auto enqueue(F &&f, Args &&...args)
            -> std::future<typename std::result_of<F(Args...)>::type> {
            using return_type = typename std::result_of<F(Args...)>::type;

            auto task_ptr = std::make_shared<std::packaged_task<return_type()>>(
                std::bind(std::forward<F>(f), std::forward<Args>(args)...));

            {
                std::unique_lock<std::mutex> lock(queue_mutex);
                if (stop_flag) throw std::runtime_error("enqueue on stopped ThreadPool");

                tasks.emplace([task_ptr]() { (*task_ptr)(); });
            }
            cond.notify_one();
            return task_ptr->get_future();
        }

        // 等待所有任务完成（不终止线程）
        void wait() {
            std::unique_lock<std::mutex> lock(queue_mutex);
            done_cond.wait(lock, [this] { return tasks.empty(); });
        }

       private:
        using Task = std::function<void()>;

        std::vector<std::thread> workers;
        std::queue<Task> tasks;

        std::mutex queue_mutex;
        std::condition_variable cond;
        std::condition_variable done_cond;

        std::atomic<bool> stop_flag;
    };

}  // namespace Translator
#endif  // TRANSLATOR_THREAD_POOL_HPP