#pragma once

#include <stdexcept>
#include <sstream>
#include <type_traits>

namespace Engine
{

    using bool_t = uint8_t;

    template <typename T>
    class CSingleton
    {
    public:
        static T &GetInstance()
        {
            static_assert(std::is_base_of_v<CSingleton<T>, T>, "T must derive from CSingleton<T>");
            static T instance{};
            return instance;
        }

        CSingleton(const CSingleton &source) = delete;
        CSingleton(CSingleton &&source) = delete;

        CSingleton &operator=(const CSingleton &rhv) = delete;
        CSingleton &operator=(CSingleton &&rhv) = delete;

        virtual ~CSingleton() = default;

    protected:
        CSingleton() = default;
    };

} // namespace Engine
