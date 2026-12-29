#pragma once

#include "common.h"
#pragma warning(push, 0)
#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h>
#pragma warning(pop)

namespace Engine
{

    class CLog final : public CSingleton<CLog>
    {
    public:
        friend CSingleton<CLog>;

        static void Init();

        inline static std::shared_ptr<spdlog::logger> &GetEngineLogger() { return m_engineLogger; }
        inline static std::shared_ptr<spdlog::logger> &GetUILogger() { return m_uiLogger; }

    private:
        static std::shared_ptr<spdlog::logger> m_engineLogger;
        static std::shared_ptr<spdlog::logger> m_uiLogger;
    };

} // namespace Engine
