#pragma once

#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Collapsible.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Space, Return or a left click on the reflected header toggles the section.
inline bool handleCollapsibleEvent(CollapsibleState &state, const ftxui::Event &e) noexcept
{
    if (isLeftPressInside(e, state.getBox()))
    {
        state.focus();
        state.toggle();
        return true;
    }
    if (isKeyPress(e))
    {
        state.toggle();
        return true;
    }
    return false;
}

} // namespace exftxui
