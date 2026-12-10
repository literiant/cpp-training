#pragma once

namespace adas
{
// 通用单例模板：Meyers 单例，局部静态对象初始化由 C++11 起保证线程安全
template <typename T>
class Singleton final
{
public:
    static T& Instance(void) noexcept
    {
        static T instance;
        return instance;
    }

    Singleton(void) = delete;
    ~Singleton(void) = delete;
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};
}  // namespace adas