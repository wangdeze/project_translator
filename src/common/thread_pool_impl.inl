#ifndef TRANSLATOR_THREAD_POOL_IMPL_INL
#define TRANSLATOR_THREAD_POOL_IMPL_INL

namespace Translator
{

    template <class F, class... Args>
    auto ThreadPool::enqueue(F&& f, Args&&... args)
        -> std::future<typename std::result_of<F(Args...)>::type> {
        using return_type = typename std::result_of<F(Args...)>::type;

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

}  // namespace Translator

#endif  // TRANSLATOR_THREAD_POOL_IMPL_INL