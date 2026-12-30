#include "pch.h"

#include "log.h"
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace Engine
{
    std::shared_ptr<spdlog::logger> CLog::m_engineConsoleLoggerPtr;
    std::shared_ptr<spdlog::logger> CLog::m_engineFileLoggerPtr;
    std::shared_ptr<spdlog::logger> CLog::m_uiConsoleLoggerPtr;
    std::shared_ptr<spdlog::logger> CLog::m_uiFileLoggerPtr;

    void CLog::Init()
    {
        spdlog::set_pattern("%^[%T] %n: %v%$");

        constexpr size_t queueSize = 10000;
        constexpr size_t threadCount = 1;
        spdlog::init_thread_pool(queueSize, threadCount);

        // C prefix stands for CONSOLE
        // F prefix stands for FILE
        m_engineConsoleLoggerPtr = spdlog::stdout_color_mt<spdlog::async_factory>("CENGINE");
        m_uiConsoleLoggerPtr = spdlog::stdout_color_mt<spdlog::async_factory>("CUI");
        m_engineFileLoggerPtr = spdlog::basic_logger_mt<spdlog::async_factory>("FENGINE", "engine_log.txt");
        m_uiFileLoggerPtr = spdlog::basic_logger_mt<spdlog::async_factory>("FUI", "ui_log.txt");
    }

} // namespace Engine
