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
        static std::shared_ptr<spdlog::logger> &GetEditorConsoleLogger() { return m_editorConsoleLoggerPtr; }
        static std::shared_ptr<spdlog::logger> &GetAssertConsoleLogger() { return m_assertConsoleLoggerPtr; }
        static std::shared_ptr<spdlog::logger> &GetCheckFileLogger() { return m_checkFileLoggerPtr; }

    private:
        static std::shared_ptr<spdlog::logger> m_engineConsoleLoggerPtr;
        static std::shared_ptr<spdlog::logger> m_editorConsoleLoggerPtr;
        static std::shared_ptr<spdlog::logger> m_assertConsoleLoggerPtr;
        static std::shared_ptr<spdlog::logger> m_checkFileLoggerPtr;
    };

} // namespace Engine

#ifndef ENGINE_SHIP

//------------------------------------------------------------------------------
// Engine console logging
//------------------------------------------------------------------------------
#define ENGINE_TRACE_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->trace(__VA_ARGS__)
#define ENGINE_INFO_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->info(__VA_ARGS__)
#define ENGINE_WARN_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->warn(__VA_ARGS__)
// NOTE: Possibly redundant ----------------------------------------------------
#define ENGINE_ERROR_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->error(__VA_ARGS__)
#define ENGINE_CRITICAL_CONSOLE_LOG(...) ::Engine::CLog::GetEngineConsoleLogger()->critical(__VA_ARGS__)
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Editor console logging
//------------------------------------------------------------------------------
#define EDITOR_TRACE_CONSOLE_LOG(...) ::Engine::CLog::GetEditorConsoleLogger()->trace(__VA_ARGS__)
#define EDITOR_INFO_CONSOLE_LOG(...) ::Engine::CLog::GetEditorConsoleLogger()->info(__VA_ARGS__)
#define EDITOR_WARN_CONSOLE_LOG(...) ::Engine::CLog::GetEditorConsoleLogger()->warn(__VA_ARGS__)
// NOTE: Possibly redundant ----------------------------------------------------
#define EDITOR_ERROR_CONSOLE_LOG(...) ::Engine::CLog::GetEditorConsoleLogger()->error(__VA_ARGS__)
#define EDITOR_CRITICAL_CONSOLE_LOG(...) ::Engine::CLog::GetEditorConsoleLogger()->critical(__VA_ARGS__)
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Assert console logging
//------------------------------------------------------------------------------
#define ASSERT_CRITICAL_CONSOLE_LOG(...) ::Engine::CLog::GetAssertConsoleLogger()->critical(__VA_ARGS__);

//------------------------------------------------------------------------------
// Release mode file logging
//------------------------------------------------------------------------------
#define CHECK_CRITICAL_FILE_LOG(...) (void(0))

#else

//------------------------------------------------------------------------------
// Engine console logging
//------------------------------------------------------------------------------
#define ENGINE_TRACE_CONSOLE_LOG(...) (void(0))
#define ENGINE_INFO_CONSOLE_LOG(...) (void(0))
#define ENGINE_WARN_CONSOLE_LOG(...) (void(0))
#define ENGINE_ERROR_CONSOLE_LOG(...) (void(0))
#define ENGINE_CRITICAL_CONSOLE_LOG(...) (void(0))

//------------------------------------------------------------------------------
// Editor console logging
//------------------------------------------------------------------------------
#define EDITOR_TRACE_CONSOLE_LOG(...) (void(0))
#define EDITOR_INFO_CONSOLE_LOG(...) (void(0))
#define EDITOR_WARN_CONSOLE_LOG(...) (void(0))
#define EDITOR_ERROR_CONSOLE_LOG(...) (void(0))
#define EDITOR_CRITICAL_CONSOLE_LOG(...) (void(0))

//------------------------------------------------------------------------------
// Assert console logging
//------------------------------------------------------------------------------
#define ASSERT_CRITICAL_CONSOLE_LOG(...) (void(0))

//------------------------------------------------------------------------------
// Release mode file logging
//------------------------------------------------------------------------------
#define CHECK_CRITICAL_FILE_LOG(...) ::Engine::CLog::GetCheckFileLogger()->critical(__VA_ARGS__);

#endif
