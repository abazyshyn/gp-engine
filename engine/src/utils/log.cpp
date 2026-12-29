#include "pch.h"

#include "log.h"

namespace Engine
{
    std::shared_ptr<spdlog::logger> CLog::m_engineLogger;
    std::shared_ptr<spdlog::logger> CLog::m_uiLogger;

    void CLog::Init()
    {
    }

} // namespace Engine
