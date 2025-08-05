#include "thread_pool.hpp"

namespace Translator
{

    ThreadPool::ThreadPool(size_t threads) : stop_flag_(false), active_tasks_(0) {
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
                        // swallow exceptions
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

    ThreadPool::~ThreadPool() {
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            stop_flag_ = true;
        }

        cond_.notify_all();
        for (auto& worker : workers_) {
            if (worker.joinable()) {
                worker.join();
            }
        }
    }

    void ThreadPool::wait() {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        done_cond_.wait(lock, [this] { return tasks_.empty() && active_tasks_ == 0; });
    }

    size_t ThreadPool::pendingTaskCount() const {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        return tasks_.size();
    }

    bool ThreadPool::allDone() const {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        return tasks_.empty() && active_tasks_ == 0;
    }

}  // namespace Translator