#pragma once

#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Dropdown.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Keyboard: when closed, Return/Space/ArrowUp/ArrowDown open the list and
// Left/Right cycle the committed selection. When open, Up/Down (and j/k) move
// the highlight, Home/End jump, Return/Space commit and close, Escape
// discards.
// Mouse: clicking the header toggles the list; clicking an open entry commits
// it.
inline bool handleDropdownEvent(DropdownState &state, const ftxui::Event &e) noexcept
{
    auto &selection   = state.getSelection();
    const auto &mouse = getMouse(e);

    bool is_left_press = isLeftMousePress(mouse);
    if (state.isOpen())
    {
        const int hit = selection.hitTestEntry(mouse.x, mouse.y);
        if (hit >= 0)
        {
            state.setCursor(hit);
            if (is_left_press)
                state.commit();
            return true;
        }
    }
    if (is_left_press)
    {
        if (state.getHeaderBox().Contain(mouse.x, mouse.y))
        {
            state.flip();
            return true;
        }
        return false;
    }

    if (!state.isOpen())
    {
        if (isKeyPress(e) || isKeyDown(e))
        {
            state.open();
            return true;
        }
        if (isKeyLeft(e))
        {
            selection.moveSelection(-1);
            return true;
        }
        if (isKeyRight(e))
        {
            selection.moveSelection(1);
            return true;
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
        state.setCursor(selection.size() - 1);
        return true;
    }
    if (isKeyPress(e))
    {
        state.commit();
        return true;
    }
    return false;
}

} // namespace exftxui
