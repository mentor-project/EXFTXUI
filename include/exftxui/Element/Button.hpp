#pragma once

#include <ftxui/dom/elements.hpp>
#include <string_view>

namespace exftxui
{

// Stateless button label. The focused button is highlighted (bold + inverted)
// and carries `focus` so it is scrolled into view inside a frame. Unlike the
// option elements, no prefix is added. Disabled buttons are dimmed.
inline ftxui::Element renderStateLessButton(std::string_view label, bool focused = false, bool disabled = false)
{
    using namespace ftxui;
    Element button = text(label);
    if (disabled)
        button = button | dim;
    if (focused && !disabled)
        button = button | bold | inverted | focus;
    return button;
}

} // namespace exftxui
