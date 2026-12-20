#pragma once

#include "exftxui/Element/ProgressBar.hpp"
#include "exftxui/State/ProgressBar.hpp"
#include <cmath>
#include <ftxui/dom/elements.hpp>
#include <string>

namespace exftxui
{

// Stateless progress bar view with a right-aligned percentage.
inline ftxui::Element renderProgressBar(const ProgressBarState &state)
{
    using namespace ftxui;

    const double progress = state.getProgress();
    const int percent     = static_cast<int>(std::lround(progress * 100.0));
    return hbox({
        renderStateLessProgressBar(static_cast<float>(progress)) | flex,
        text(" " + std::to_string(percent) + "%"),
    });
}

} // namespace exftxui
