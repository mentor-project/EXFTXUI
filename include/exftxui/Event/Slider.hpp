#pragma once

#include "exftxui/Helper/Box.hpp"
#include "exftxui/Helper/KeyBoard.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Slider.hpp"
#include <ftxui/component/event.hpp>

namespace exftxui
{

// Keyboard: arrow keys / h/j/k/l move by one step; PageUp/PageDown move by ten
// steps; Home/End jump to the bounds.
// Mouse: left click inside the reflected track sets the value; dragging moves
// it until the button is released.
inline bool handleSliderEvent(SliderState &state, const ftxui::Event &e) noexcept
{
    if (e.is_mouse())
    {
        const auto &mouse  = getMouse(e);
        const auto &box    = state.getBox();
        const auto width   = getBoxWidth(box);
        const auto ratioAt = [&](int x) noexcept
        {
            return static_cast<double>(x - box.x_min) / width;
        };

        if (isLeftPressInside(mouse, box))
        {
            state.focus();
            state.setDragging(true);
            state.setValueFromRatio(ratioAt(mouse.x));
            return true;
        }
        if (state.isDragging())
        {
            if (mouse.motion == ftxui::Mouse::Released)
            {
                state.setDragging(false);
                return true;
            }
            if (mouse.motion == ftxui::Mouse::Moved)
            {
                state.setValueFromRatio(ratioAt(mouse.x));
                return true;
            }
        }
        return false;
    }

    if (isKeyLeft(e) || isKeyDown(e))
    {
        state.decrement();
        return true;
    }
    if (isKeyUp(e) || isKeyRight(e))
    {
        state.increment();
        return true;
    }
    if (e == ftxui::Event::PageDown)
    {
        state.setValue(state.getValue() - state.getStep() * 10.0);
        return true;
    }
    if (e == ftxui::Event::PageUp)
    {
        state.setValue(state.getValue() + state.getStep() * 10.0);
        return true;
    }
    if (e == ftxui::Event::Home)
    {
        state.setValue(state.getMin());
        return true;
    }
    if (e == ftxui::Event::End)
    {
        state.setValue(state.getMax());
        return true;
    }
    return false;
}

} // namespace exftxui
