#pragma once

#include "exftxui/Element/Button.hpp"
#include "exftxui/State/Toggle.hpp"
#include <algorithm>
#include <ftxui/dom/elements.hpp>
#include <utility>
#include <vector>

namespace exftxui
{

// Stateless horizontal toggle view. The selected entry is highlighted with
// bold + inverted; no prefix is added. Each entry reflects its own hit box so
// clicking an entry selects it.
inline ftxui::Element renderToggle(const ToggleState &state)
{
    using namespace ftxui;

    Elements entries;
    const int count    = state.size();
    const int selected = std::clamp(state.getSelected(), 0, std::max(0, count - 1));
    entries.reserve(static_cast<std::size_t>(std::max(0, count)) * 2);
    for (int i = 0; i < count; ++i)
    {
        if (i > 0)
            entries.push_back(text("  "));
        entries.push_back(renderStateLessButton(state.getEntry(i), i == selected) | reflect(state.entryBox(i)));
    }
    return hbox(std::move(entries));
}

} // namespace exftxui
