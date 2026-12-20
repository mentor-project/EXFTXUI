#pragma once

#include "exftxui/Event/Mouse.hpp"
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
    ToggleState &selection = state.getSelection();
    if (e.is_mouse())
    {
        if (!isLeftMousePress(e))
            return false;
        const ftxui::Mouse &mouse = getMouse(e);
        if (state.isOpen())
        {
            const int hit = selection.hitTestEntry(mouse.x, mouse.y);
            if (hit >= 0)
            {
                state.setCursor(hit);
                state.commit();
                return true;
            }
        }
        if (state.getHeaderBox().Contain(mouse.x, mouse.y))
        {
            if (state.isOpen())
                state.close();
            else
                state.open();
            return true;
        }
        return false;
    }

    if (!state.isOpen())
    {
        if (e == ftxui::Event::Return || e == ftxui::Event::ArrowDown || e == ftxui::Event::ArrowUp)
        {
            state.open();
            return true;
        }
        if (e == ftxui::Event::Character(' '))
        {
            state.open();
            return true;
        }
        if (e == ftxui::Event::ArrowLeft || e == ftxui::Event::Character('h'))
        {
            selection.moveSelection(-1);
            return true;
        }
        if (e == ftxui::Event::ArrowRight || e == ftxui::Event::Character('l'))
        {
            selection.moveSelection(1);
            return true;
        }
        return false;
    }

    if (e == ftxui::Event::ArrowUp || e == ftxui::Event::Character('k'))
    {
        state.moveCursor(-1);
        return true;
    }
    if (e == ftxui::Event::ArrowDown || e == ftxui::Event::Character('j'))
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
    if (e == ftxui::Event::Return || e == ftxui::Event::Character(' '))
    {
        state.commit();
        return true;
    }
    if (e == ftxui::Event::Escape)
    {
        state.close();
        return true;
    }
    return false;
}

} // namespace exftxui
