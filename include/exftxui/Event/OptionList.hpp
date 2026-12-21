#pragma once

#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/OptionList.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Pure state transition for cursor movement shared by every option list.
// Returns true when the event is a navigation key or a mouse movement:
//   - left click on a row moves the cursor to that row;
//   - mouse wheel up/down over a row moves the cursor by one entry.
inline bool handleOptionListMove(OptionListState &state, const ftxui::Event &e) noexcept
{
    if (e.is_mouse())
    {
        const auto &mouse = getMouse(e);
        const auto hit    = state.hitTestRow(mouse.x, mouse.y);
        if (isLeftMousePress(mouse))
        {
            if (hit >= 0)
            {
                state.setCursor(hit);
                return true;
            }
            return false;
        }
        if (isMouseWheel(mouse))
        {
            if (hit >= 0)
            {
                state.moveCursor(mouse.button == ftxui::Mouse::WheelUp ? -1 : 1);
                return true;
            }
        }
        return false;
    }
    if (isKeyUp(e))
    {
        state.moveCursor(-1);
        return true;
    }
    if (isKeyDown(e))
    {
        state.moveCursor(1);
        return true;
    }
    if (e == ftxui::Event::Home)
    {
        state.setCursor(0);
        return true;
    }
    if (e == ftxui::Event::End)
    {
        state.setCursor(state.size() - 1);
        return true;
    }
    return false;
}

// Unified event transition for an option list, including navigation,
// activation and mouse interaction:
//   - movement keys / mouse wheel / Home+End move the cursor;
//   - Space activates the current entry in choice mode, or toggles the
//     current entry in single/multiple mode;
//   - Return activates the current entry (recorded as a pending activation,
//     consumed via OptionListState::consumeActivated(int &));
//   - a left click on a row moves the cursor to it, then activates it in
//     choice mode or toggles it in single/multiple mode.
inline bool handleOptionListEvent(OptionListState &state, const ftxui::Event &e) noexcept
{
    if (e.is_mouse())
    {
        const auto &mouse = getMouse(e);
        if (isLeftMousePress(mouse))
        {
            const int hit = state.hitTestRow(mouse.x, mouse.y);
            if (hit < 0)
                return false;
            state.setCursor(hit);
            if (state.getMode() == OptionMode::choice)
                state.activateCursor();
            else
                state.toggleCursor();
            return true;
        }
        return handleOptionListMove(state, e);
    }

    if (isKeyPress(e))
    {
        if (state.getMode() == OptionMode::choice)
            state.activateCursor();
        else
            state.toggleCursor();
        return true;
    }
    return handleOptionListMove(state, e);
}

} // namespace exftxui
