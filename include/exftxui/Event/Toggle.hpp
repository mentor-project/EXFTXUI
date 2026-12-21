#pragma once

#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Toggle.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Pure state transition for a horizontal single-selection control. Left/Right
// (and h/l) move the selection; Home/End jump to the boundaries; a left click
// selects the clicked entry.
inline bool handleToggleEvent(ToggleState &state, const ftxui::Event &e) noexcept
{
    if (e.is_mouse())
    {
        const auto &mouse = getMouse(e);
        if (isLeftMousePress(mouse))
        {
            const auto hit = state.hitTestEntry(mouse.x, mouse.y);
            if (hit >= 0)
            {
                state.setSelected(hit);
                return true;
            }
        }
        return false;
    }
    if (isKeyLeft(e))
    {
        state.moveSelection(-1);
        return true;
    }
    if (isKeyRight(e))
    {
        state.moveSelection(1);
        return true;
    }
    if (e == ftxui::Event::Home)
    {
        state.setSelected(0);
        return true;
    }
    if (e == ftxui::Event::End)
    {
        state.setSelected(state.size() - 1);
        return true;
    }
    return false;
}

} // namespace exftxui
