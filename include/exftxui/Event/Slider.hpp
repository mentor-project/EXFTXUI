#pragma once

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
        const ftxui::Mouse &mouse = getMouse(e);
        const ftxui::Box &box     = state.getBox();
        const double width        = static_cast<double>(box.x_max - box.x_min);
        const auto ratioAt        = [&](int x) noexcept
        {
            if (width <= 0.0)
                return 0.0;
            return static_cast<double>(x - box.x_min) / width;
        };

        if (mouse.button == ftxui::Mouse::Left && mouse.motion == ftxui::Mouse::Pressed &&
            box.Contain(mouse.x, mouse.y))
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

    if (e == ftxui::Event::ArrowLeft || e == ftxui::Event::Character('h') ||
        e == ftxui::Event::ArrowDown || e == ftxui::Event::Character('j'))
    {
        state.decrement();
        return true;
    }
    if (e == ftxui::Event::ArrowRight || e == ftxui::Event::Character('l') ||
        e == ftxui::Event::ArrowUp || e == ftxui::Event::Character('k'))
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
