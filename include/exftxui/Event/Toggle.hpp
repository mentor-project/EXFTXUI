#pragma once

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
        if (isLeftMousePress(e))
        {
            const ftxui::Mouse &mouse = getMouse(e);
            const int hit             = state.hitTestEntry(mouse.x, mouse.y);
            if (hit >= 0)
            {
                state.setSelected(hit);
                return true;
            }
        }
        return false;
    }
    if (e == ftxui::Event::ArrowLeft || e == ftxui::Event::Character('h'))
    {
        state.moveSelection(-1);
        return true;
    }
    if (e == ftxui::Event::ArrowRight || e == ftxui::Event::Character('l'))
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
