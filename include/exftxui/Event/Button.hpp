#pragma once

#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Button.hpp"

namespace exftxui
{

// Return/Space or a left click inside the reflected button box activates an
// enabled button. The caller routes events to the focused widget and checks
// `state.consumePress()` afterwards.
inline bool handleButtonEvent(ButtonState &state, const ftxui::Event &e) noexcept
{
    if (state.isDisabled())
        return false;
    if (e.is_mouse())
    {
        const auto &mouse = getMouse(e);
        if (isMouseInside(mouse, state.getBox()))
        {
            state.focus();
            if (isLeftMousePress(mouse))
                state.press();
            return true;
        }
        return false;
    }
    if (isKeyPress(e))
    {
        state.press();
        return true;
    }
    return false;
}

} // namespace exftxui
