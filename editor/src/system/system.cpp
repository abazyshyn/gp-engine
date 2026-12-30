#include "pch.h"

#include "system.h"

namespace Editor
{

    void CSystem::Init()
    {
        Engine::Platform::InitConsole();
        Engine::CLog::Init();
        ENGINE_INFO_CONSOLE_LOG("Loggers initialized");
        UI_INFO_CONSOLE_LOG("System initialized");
    }

    void CSystem::Shutdown()
    {
        UI_INFO_CONSOLE_LOG("Shutting down system");
        UI_INFO_CONSOLE_LOG("System shutted down");
        std::cin.ignore();
        std::cin.get();
        Engine::Platform::ShutdownConsole();
    }

    void CSystem::Run()
    {
        // for (;;)
        //{
        //
    }

} // namespace Editor
