#include "pch.h"

#include "platform/console.h"

namespace Engine
{

    namespace Platform
    {

        bool InitConsole()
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

        void ShutdownConsole()
        {
            FreeConsole();
        }

    } // namespace Platform

} // namespace Engine
