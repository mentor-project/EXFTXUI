#pragma once

#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Button.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Return/Space or a left click inside the reflected button box activates an
// enabled button. The caller routes events to the focused widget and checks
// `state.consumePress()` afterwards.
inline bool handleButtonEvent(ButtonState &state, const ftxui::Event &e) noexcept
{
    if (state.isDisabled())
        return false;
    if (isLeftPressInside(e, state.getBox()))
    {
        state.focus();
        state.press();
        return true;
    }
    if (e == ftxui::Event::Return || e == ftxui::Event::Character(' '))
    {
        state.press();
        return true;
    }
    return false;
}

} // namespace exftxui
