#include "pch.h"

#include "system.h"

namespace Editor
{

    void CSystem::Init()
    {
        Engine::Platform::InitConsole();
        Engine::CLog::Init();
        ENGINE_INFO_CONSOLE_LOG("Loggers initialized");
        EDITOR_INFO_CONSOLE_LOG("System initialized");
        ASSERT(0);
        CHECK(0);
    }

    void CSystem::Shutdown()
    {
        EDITOR_INFO_CONSOLE_LOG("Shutting down system");
        EDITOR_INFO_CONSOLE_LOG("System shutted down");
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
