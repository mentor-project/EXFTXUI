#pragma once

#include "exftxui/Event/Mouse.hpp"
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
        const ftxui::Mouse &mouse = getMouse(e);
        const int hit             = state.hitTestRow(mouse.x, mouse.y);
        if (mouse.button == ftxui::Mouse::Left && mouse.motion == ftxui::Mouse::Pressed)
        {
            if (hit >= 0)
            {
                state.setCursor(hit);
                return true;
            }
            return false;
        }
        if (mouse.button == ftxui::Mouse::WheelUp || mouse.button == ftxui::Mouse::WheelDown)
        {
            if (hit >= 0)
            {
                state.moveCursor(mouse.button == ftxui::Mouse::WheelUp ? -1 : 1);
                return true;
            }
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
        if (!state.empty())
            state.setCursor(0);
        return true;
    }
    if (e == ftxui::Event::End)
    {
        if (!state.empty())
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
        const ftxui::Mouse &mouse = getMouse(e);
        if (mouse.button == ftxui::Mouse::Left && mouse.motion == ftxui::Mouse::Pressed)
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

    if (e == ftxui::Event::Character(' '))
    {
        if (!state.empty())
        {
            if (state.getMode() == OptionMode::choice)
                state.activateCursor();
            else
                state.toggleCursor();
        }
        return true;
    }
    if (e == ftxui::Event::Return)
    {
        if (!state.empty())
            state.activateCursor();
        return true;
    }
    return handleOptionListMove(state, e);
}

} // namespace exftxui
