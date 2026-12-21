#pragma once

#include <ftxui/screen/box.hpp>

namespace exftxui
{

inline int getBoxWidth(const ftxui::Box &box) noexcept
{
    return box.x_max - box.x_min;
}

inline int getBoxHeight(const ftxui::Box &box) noexcept
{
    return box.y_max - box.y_min;
}

} // namespace exftxui
