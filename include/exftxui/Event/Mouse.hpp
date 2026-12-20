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

inline bool isLeftMousePress(const ftxui::Event &event) noexcept
{
    if (!event.is_mouse())
        return false;
    const ftxui::Mouse &mouse = detail::mouseOf(event);
    return mouse.button == ftxui::Mouse::Left && mouse.motion == ftxui::Mouse::Pressed;
}

inline bool isMouseInside(const ftxui::Event &event, const ftxui::Box &box) noexcept
{
    if (!event.is_mouse())
        return false;
    const ftxui::Mouse &mouse = detail::mouseOf(event);
    return box.Contain(mouse.x, mouse.y);
}

inline bool isLeftClickInside(const ftxui::Event &event, const ftxui::Box &box) noexcept
{
    return isLeftMousePress(event) && isMouseInside(event, box);
}

} // namespace exftxui
