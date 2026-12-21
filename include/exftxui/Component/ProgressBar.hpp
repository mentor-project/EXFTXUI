#pragma once

#include "exftxui/Element/ProgressBar.hpp"
#include "exftxui/State/ProgressBar.hpp"
#include <cmath>

namespace exftxui
{

// Stateless progress bar view with a right-aligned percentage.
inline ftxui::Element renderProgressBar(const ProgressBarState &state)
{
    using namespace ftxui;

    const auto progress = state.getProgress();
    const auto percent  = std::lround(progress * 100.0f);
    return hbox({
        renderStateLessProgressBar(progress) | flex,
        text(" " + std::to_string(percent) + "%"),
    });
}

} // namespace exftxui
