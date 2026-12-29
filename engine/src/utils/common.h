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
        static GetInstance()
        {
            if constexpr (std::is_base_of<CSingleton, T>::value)
            {
                // TODO: add custom logger and assertion
                std::stringstream ss;
                ss << "Provided type \"" << typeid(T).name() << "\" is not derived from the base CSingleton";
                throw std::runtime_error(ss.str());
            }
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
