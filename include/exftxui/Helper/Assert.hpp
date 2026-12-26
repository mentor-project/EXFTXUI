#pragma once

#include <cstdlib>
#include <iostream>
#include <sstream>

namespace exftxui
{
namespace detail
{

inline void append(std::ostringstream &)
{
}

template <typename First, typename... Rest>
inline void append(std::ostringstream &oss, First &&first, Rest &&...rest)
{
    oss << std::forward<First>(first);
    append(oss, std::forward<Rest>(rest)...);
}

} // namespace detail
} // namespace exftxui

#ifdef assert
#undef assert
#endif

#ifdef NDEBUG
#define assert(expr, ...) ((void)0)
#else
#define assert(expr, ...)                                           \
    do                                                              \
    {                                                               \
        if (!(expr))                                                \
        {                                                           \
            std::ostringstream _oss;                                \
            exftxui::detail::append(_oss, ##__VA_ARGS__);           \
            std::cerr << "[ASSERT] " << __FILE__ << ":" << __LINE__ \
                      << " " << _oss.str() << std::endl;            \
            std::abort();                                           \
        }                                                           \
    } while (0)
#endif

#ifdef NDEBUG
#define unreachable(...) ((void)0)
#else
#define unreachable(...)                                             \
    do                                                               \
    {                                                                \
        std::ostringstream _oss;                                     \
        exftxui::detail::append(_oss, ##__VA_ARGS__);                \
        std::cerr << "[UNREACHABLE] " << __FILE__ << ":" << __LINE__ \
                  << " " << _oss.str() << std::endl;                 \
        std::abort();                                                \
    } while (0)
#endif
