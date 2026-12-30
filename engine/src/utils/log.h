#pragma once

#pragma warning(push, 0)
#include <spdlog/spdlog.h>
#include <spdlog/async.h>
#include <spdlog/fmt/ostr.h>
#pragma warning(pop)

namespace Engine
{

    class CLog
    {
    public:
        static void Init();

        static std::shared_ptr<spdlog::logger> &GetEngineConsoleLogger() { return m_engineConsoleLoggerPtr; }
        static std::shared_ptr<spdlog::logger> &GetEngineFileLogger() { return m_engineFileLoggerPtr; }
        static std::shared_ptr<spdlog::logger> &GetUIConsoleLogger() { return m_uiConsoleLoggerPtr; }
        static std::shared_ptr<spdlog::logger> &GetUIFileLogger() { return m_uiFileLoggerPtr; }

    private:
        static std::shared_ptr<spdlog::logger> m_engineConsoleLoggerPtr;
        static std::shared_ptr<spdlog::logger> m_engineFileLoggerPtr;
        static std::shared_ptr<spdlog::logger> m_uiConsoleLoggerPtr;
        static std::shared_ptr<spdlog::logger> m_uiFileLoggerPtr;
    };

#ifndef ENGINE_SHIP
// Console log macros
#define ENGINE_TRACE_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->trace(__VA_ARGS__)
#define ENGINE_INFO_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->info(__VA_ARGS__)
#define ENGINE_WARN_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->warn(__VA_ARGS__)
#define UI_TRACE_CONSOLE_LOG(...) ::Engine::CLog::GetUIConsoleLogger()->trace(__VA_ARGS__)
#define UI_INFO_CONSOLE_LOG(...) ::Engine::CLog::GetUIConsoleLogger()->info(__VA_ARGS__)
#define UI_WARN_CONSOLE_LOG(...) ::Engine::CLog::GetUIConsoleLogger()->warn(__VA_ARGS__)
// File log macros
#define ENGINE_ERROR_FILE_LOG(...)
#define ENGINE_CRITICAL_FILE_LOG(...)
#define UI_ERROR_FILE_LOG(...)
#define UI_CRITICAL_FILE_LOG(...)
#else
// Console log macros
#define ENGINE_TRACE_CONSOLE_LOG(...)
#define ENGINE_INFO_CONSOLE_LOG(...)
#define ENGINE_WARN_CONSOLE_LOG(...)
#define UI_TRACE_CONSOLE_LOG(...)
#define UI_INFO_CONSOLE_LOG(...)
#define UI_WARN_CONSOLE_LOG(...)
// File log macros
#define ENGINE_ERROR_FILE_LOG(...) ::Engine::CLog::GetEngineFileLogger()->error(__VA_ARGS__)
#define ENGINE_CRITICAL_FILE_LOG(...) ::Engine::CLog::GetEngineFileLogger()->critical(__VA_ARGS__)
#define UI_ERROR_FILE_LOG(...) ::Engine::CLog::GetUIFileLogger()->error(__VA_ARGS__)
#define UI_CRITICAL_FILE_LOG(...) ::Engine::CLog::GetUIFileLogger()->critical(__VA_ARGS__)
#endif

} // namespace Engine
