#pragma once

#include "exftxui/Event/Mouse.hpp"
#include "exftxui/Event/Toggle.hpp"
#include "exftxui/State/ConfirmDialog.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Full keyboard/mouse transition for a confirmation dialog:
//   - Left/Right (and h/l, Home/End) move the highlighted option;
//   - Return or Space confirms the highlighted option;
//   - a left click on an option selects and confirms it;
//   - Escape cancels the dialog.
// Returns true when the event was consumed.
inline bool handleConfirmDialogEvent(ConfirmDialogState &state, const ftxui::Event &e) noexcept
{
    ToggleState &selection = state.getSelection();
    if (e.is_mouse())
    {
        if (isLeftMousePress(e))
        {
            const ftxui::Mouse &mouse = getMouse(e);
            const int hit             = selection.hitTestEntry(mouse.x, mouse.y);
            if (hit >= 0)
            {
                selection.setSelected(hit);
                state.confirm();
                return true;
            }
        }
        return false;
    }
    if (handleToggleEvent(selection, e))
        return true;
    if (e == ftxui::Event::Return || e == ftxui::Event::Character(' '))
    {
        state.confirm();
        return true;
    }
    if (e == ftxui::Event::Escape)
    {
        state.cancel();
        return true;
    }
    return false;
}

} // namespace exftxui
