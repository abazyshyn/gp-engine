#pragma once

#include "log.h"
#include <filesystem>
#include <cstdlib>

namespace Engine
{

#if (defined(ENGINE_PLATFORM_WINDOWS) || defined(ENGINE_PLATFORM_LINUX)) && defined(ENGINE_SHIP)

#define CHECK(x)                                                                                                                         \
    do                                                                                                                                   \
    {                                                                                                                                    \
        if (!(x))                                                                                                                        \
        {                                                                                                                                \
            CHECK_CRITICAL_FILE_LOG("Check '{0}' failed at {1}:{2}", #x, std::filesystem::path(__FILE__).filename().string(), __LINE__); \
            std::abort();                                                                                                                \
        }                                                                                                                                \
    } while (0)

#define ASSERT(x) ((void)0)

#elif defined(ENGINE_PLATFORM_WINDOWS)

#define ASSERT(x)                                                                                                                                \
    do                                                                                                                                           \
    {                                                                                                                                            \
        if (!(x))                                                                                                                                \
        {                                                                                                                                        \
            ASSERT_CRITICAL_CONSOLE_LOG("Assertion '{0}' failed at {1}:{2}", #x, std::filesystem::path(__FILE__).filename().string(), __LINE__); \
            __debugbreak();                                                                                                                      \
        }                                                                                                                                        \
    } while (0)

#define CHECK(x) ((void)0)

#elif defined(ENGINE_PLATFORM_LINUX)

#define ASSERT(x)                                                                                                                                \
    do                                                                                                                                           \
    {                                                                                                                                            \
        if (!(x))                                                                                                                                \
        {                                                                                                                                        \
            ASSERT_CRITICAL_CONSOLE_LOG("Assertion '{0}' failed at {1}:{2}", #x, std::filesystem::path(__FILE__).filename().string(), __LINE__); \
            raise(SIGTRAP);                                                                                                                      \
        }                                                                                                                                        \
    } while (0)

#define CHECK(x) ((void)0)

#else
#error Engine supports only Linux and Windows.
#endif

} // namespace Engine
