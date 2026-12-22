#pragma once

#include "exftxui/Event/Toggle.hpp"
#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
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
    if (handleToggleEvent(selection, e) && isLeftMousePress(e) || isKeyPress(e))
    {
        if (selection.getSelected() == 0)
            state.confirm();
        else
            state.cancel();
        return true;
    }
    return false;
}

} // namespace exftxui
