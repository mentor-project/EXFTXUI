#pragma once

#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Checkbox.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Space, Return or a left click inside the reflected checkbox row toggles it.
inline bool handleCheckboxEvent(CheckboxState &state, const ftxui::Event &e) noexcept
{
    if (e.is_mouse())
    {
        const auto &mouse = getMouse(e);
        if (isMouseInside(mouse, state.getBox()))
        {
            state.focus();
            if (isLeftMousePress(mouse))
                state.toggle();
            return true;
        }
        return false;
    }
    if (isKeyPress(e))
    {
        state.toggle();
        return true;
    }
    return false;
}

} // namespace exftxui
