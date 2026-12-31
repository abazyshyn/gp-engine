#include "pch.h"

#include "log.h"
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace Engine
{
    std::shared_ptr<spdlog::logger> CLog::m_engineConsoleLoggerPtr;
    std::shared_ptr<spdlog::logger> CLog::m_editorConsoleLoggerPtr;
    std::shared_ptr<spdlog::logger> CLog::m_assertConsoleLoggerPtr;
    std::shared_ptr<spdlog::logger> CLog::m_checkFileLoggerPtr;

    void CLog::Init()
    {
        spdlog::set_pattern("%^[%T] %n: %v%$");

        m_engineConsoleLoggerPtr = spdlog::stdout_color_mt("ENGINE");
        m_editorConsoleLoggerPtr = spdlog::stdout_color_mt("EDITOR");
        m_assertConsoleLoggerPtr = spdlog::stdout_color_mt("ASSERT");
        m_checkFileLoggerPtr = spdlog::basic_logger_mt("CHECK", "engine_log.txt");

        m_assertConsoleLoggerPtr->flush_on(spdlog::level::critical);
        m_checkFileLoggerPtr->flush_on(spdlog::level::critical);
    }

} // namespace Engine
