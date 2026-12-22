#pragma once

#include "exftxui/Element/Button.hpp"
#include "exftxui/Helper/Assert.hpp"
#include "exftxui/State/Toggle.hpp"

namespace exftxui
{

// Stateless horizontal toggle view. The selected entry is highlighted with
// bold + inverted; no prefix is added. Each entry reflects its own hit box so
// clicking an entry selects it.
inline ftxui::Element renderToggle(const ToggleState &state)
{
    const auto count = state.size();
    assert(count > 0, "Can not render a Toggle without options");

    using namespace ftxui;

    Elements entries;
    const auto selected = std::clamp(state.getSelected(), 0, count - 1);
    entries.reserve(count * 2);

    entries.push_back(renderStateLessButton(state.getEntry(0), 0 == selected) | reflect(state.entryBox(0)));
    for (int i = 1; i < count; ++i)
    {
        entries.push_back(text("  "));
        entries.push_back(renderStateLessButton(state.getEntry(i), i == selected) | reflect(state.entryBox(i)));
    }

    return hbox(std::move(entries));
}

} // namespace exftxui
