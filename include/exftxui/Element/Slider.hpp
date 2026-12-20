#pragma once

#include <algorithm>
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

// Stateless slider bar. `ratio` is clamped to [0, 1].
inline ftxui::Element renderStateLessSlider(float ratio, bool focused = false)
{
    using namespace ftxui;
    const float clamped = std::clamp(ratio, 0.0f, 1.0f);
    Element bar         = gauge(clamped) | flex;
    if (focused)
        bar = bar | bold | focus;
    return bar;
}

} // namespace exftxui
