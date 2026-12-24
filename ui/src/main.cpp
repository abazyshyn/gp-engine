#include <engine.h>

#ifdef ENGINE_PLATFORM_WINDOWS
#include <windows.h>
#include <iostream>
#include <cstdio>

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PSTR psCmdLine, _In_ int iCmdShow)
{
    Engine::InitWindowsConsole();
    std::cout << "Console initialized successfully.\n";
    std::cout << "Press Enter to exit...\n";
    std::cin.get();
    Engine::ShutdownWindowsConsole();
    return EXIT_SUCCESS;
}
#endif
