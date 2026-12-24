#include "pch.h"

#include "console.h"

namespace Engine
{

    bool InitWindowsConsole()
    {
        if (AllocConsole())
        {
            FILE *fp;
            freopen_s(&fp, "CONOUT$", "w", stdout);
            freopen_s(&fp, "CONOUT$", "w", stderr);
            freopen_s(&fp, "CONIN$", "r", stdin);
            std::cout.clear();
            std::cerr.clear();
            std::cin.clear();
            return true;
        }
        return false;
    }

    void ShutdownWindowsConsole()
    {
        FreeConsole();
    }

} // namespace Engine
