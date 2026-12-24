namespace Engine
{

    class CThreadPool
    {
    public:
        explicit CThreadPool(uint32_t count = 0);
        ~CThreadPool();

        void Enqueue(std::function<void> fn);
        template <typename F, typename... Args>
        auto Submit(F &&fn, Args &&...args) -> std::future<decltype(fn(args...))>
        {
            auto task = std::bind(std::forward<F>(fn), std::forward<Args>(args)...);
            auto taskPtr = std::make_shared<std::packaged_task<decltype(fn(args...))()>>(task);
            auto taskVoidWrapper = [taskPtr]
            { (*taskPtr)(); };
            Enqueue(taskVoidWrapper);
            return taskPtr->get_future();
        }

    private:
        void Init(uint32_t count);
        void Shutdown();
        void ThreadWork();

    private:
        mutable std::mutex m_queueMutex;
        std::condition_variable m_queueConditionVariable;
        std::vector<std::jthread> m_threads;
        std::deque<std::function<void>> m_taskQueue;
        bool_t m_isShutdownRequested;

        uint8_t _padding[7] = {};
    };

} // namespace Engine
