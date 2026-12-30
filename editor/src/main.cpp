#include "pch.h"
#include "system/system.h"

using namespace Editor;

#ifdef ENGINE_PLATFORM_WINDOWS
#include <windows.h>

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PSTR psCmdLine, _In_ int iCmdShow)
{
    auto &system = CSystem::GetInstance();

    system.Init();
    system.Run();
    system.Shutdown();

    return EXIT_SUCCESS;
}
#endif
