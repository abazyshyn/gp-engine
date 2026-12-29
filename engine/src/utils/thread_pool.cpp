#include "pch.h"

#include "thread_pool.h"

namespace Engine
{

    CThreadPool::CThreadPool(uint32_t count)
    {
        Init(count);
    }

    CThreadPool::~CThreadPool()
    {
        Shutdown();
    }

    void CThreadPool::Enqueue(std::function<void()> task)
    {
        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            if (m_isShutdownRequested)
            {
                // TODO: Runtime error. Custom Engine ASSERT with log.
            }
            m_taskQueue.push_back(std::move(task));
        }
        m_queueConditionVariable.notify_one();
    }

    void CThreadPool::Init(uint32_t count)
    {
        if (!count)
        {
            count = std::thread::hardware_concurrency();
        }

        m_threads.reserve(count);
        for (uint32_t i = 0; i < count; ++i)
        {
            m_threads.emplace_back([this] {
                ThreadWork();
            });
        }
    }

    void CThreadPool::Shutdown()
    {
        {
            std::unique_lock<std::mutex> ulock(m_queueMutex);
            m_isShutdownRequested = 1;
        }
        m_queueConditionVariable.notify_all();
    }

    void CThreadPool::ThreadWork()
    {
        for (;;)
        {
            std::function<void()> task;
            {
                std::unique_lock<std::mutex> ulock(m_queueMutex);
                m_queueConditionVariable.wait(ulock, [this] {
                    return m_isShutdownRequested || !m_taskQueue.empty();
                });
                if (m_isShutdownRequested && m_taskQueue.empty())
                {
                    return;
                }
                task = std::move(m_taskQueue.front());
                m_taskQueue.pop_front();
            }
            try
            {
                task();
            }
            catch (...)
            {
                // TODO: Custom Engine log that task failed.
            }
        }
    }

} // namespace Engine
