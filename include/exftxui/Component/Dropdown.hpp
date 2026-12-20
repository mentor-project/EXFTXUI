#pragma once

#include "exftxui/Element/Option.hpp"
#include "exftxui/State/Dropdown.hpp"
#include <algorithm>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <utility>
#include <vector>

namespace exftxui
{

// Stateless dropdown view. Closed: a bordered header showing the committed
// value. Open: the header plus a scrollable option list below it. The header
// and entries reflect their own hit boxes for mouse interaction.
inline ftxui::Element renderDropdown(const DropdownState &state)
{
    using namespace ftxui;

    const ToggleState &selection = state.getSelection();
    const std::string &selected  = selection.getSelectedLabel();
    Element header               = hbox({
        text(selected.empty() ? " " : selected) | bold,
        text(state.isOpen() ? "  ▲" : "  ▼"),
    });

    if (!state.isOpen())
        return (header | border) | reflect(state.headerBox());

    Elements rows;
    const int count  = selection.size();
    const int cursor = std::clamp(state.getCursor(), 0, std::max(0, count - 1));
    for (int i = 0; i < count; ++i)
    {
        rows.push_back(renderStateLessOption(OptionMode::choice, selection.getEntry(i), false, i == cursor) |
                       reflect(selection.entryBox(i)));
    }

    return vbox({
               header | reflect(state.headerBox()),
               separator(),
               vbox(std::move(rows)) | frame | vscroll_indicator | size(HEIGHT, LESS_THAN, 8),
           }) |
           border;
}

} // namespace exftxui
