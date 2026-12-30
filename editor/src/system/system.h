#pragma once

#include <engine.h>

namespace Editor
{

    class CSystem final : public Engine::CSingleton<CSystem>
    {
    public:
        void Init();
        void Shutdown();
        void Run();

    private:
        friend Engine::CSingleton<CSystem>;

        CSystem() = default;
        ~CSystem() = default;
    };

} // namespace Editor
