#include <engine.h>

#ifdef ENGINE_PLATFORM_WINDOWS
#include <windows.h>
#include <iostream>

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PSTR psCmdLine, _In_ int iCmdShow)
{
    Engine::CThreadPool threadPool;
    auto consoleTask = threadPool.Submit([] {
        Engine::InitWindowsConsole();
        std::cout << "Hello" << std::endl;
        std::cin.get();
        Engine::ShutdownWindowsConsole();
    });
    consoleTask.get();
    return EXIT_SUCCESS;
}
#endif
