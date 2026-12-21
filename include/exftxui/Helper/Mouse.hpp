#pragma once

#include <ftxui/component/event.hpp>
#include <ftxui/component/mouse.hpp>
#include <ftxui/screen/box.hpp>

namespace exftxui
{

namespace detail
{

// ftxui::Event::mouse() is not const-qualified even though it only returns the
// stored mouse data; this helper lets const event references access it.
inline const ftxui::Mouse &mouseOf(const ftxui::Event &event) noexcept
{
    return const_cast<ftxui::Event &>(event).mouse();
}

} // namespace detail

inline const ftxui::Mouse &getMouse(const ftxui::Event &event) noexcept
{
    return detail::mouseOf(event);
}

inline bool isMouseWheel(const ftxui::Mouse &mouse) noexcept
{
    return mouse.button == ftxui::Mouse::WheelUp || mouse.button == ftxui::Mouse::WheelDown;
}

inline bool isMouseWheel(const ftxui::Event &event) noexcept
{
    if (!event.is_mouse())
        return false;
    return isMouseWheel(getMouse(event));
}

inline bool isLeftMousePress(const ftxui::Mouse &mouse) noexcept
{
    return mouse.button == ftxui::Mouse::Left && mouse.motion == ftxui::Mouse::Pressed;
}

inline bool isLeftMousePress(const ftxui::Event &event) noexcept
{
    if (!event.is_mouse())
        return false;
    return isLeftMousePress(getMouse(event));
}

inline bool isMouseInside(const ftxui::Mouse &mouse, const ftxui::Box &box) noexcept
{
    return box.Contain(mouse.x, mouse.y);
}

inline bool isMouseInside(const ftxui::Event &event, const ftxui::Box &box) noexcept
{
    if (!event.is_mouse())
        return false;
    return isMouseInside(getMouse(event), box);
}

inline bool isLeftPressInside(const ftxui::Mouse &mouse, const ftxui::Box &box) noexcept
{
    return isLeftMousePress(mouse) && isMouseInside(mouse, box);
}

inline bool isLeftPressInside(const ftxui::Event &event, const ftxui::Box &box) noexcept
{
    return isLeftMousePress(event) && isMouseInside(event, box);
}

} // namespace exftxui
