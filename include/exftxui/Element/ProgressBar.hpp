#pragma once

#include <algorithm>
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

// Stateless progress bar. `progress` is clamped to [0, 1].
inline ftxui::Element renderStateLessProgressBar(float progress)
{
    using namespace ftxui;
    return gauge(std::clamp(progress, 0.0f, 1.0f)) | flex;
}

} // namespace exftxui
