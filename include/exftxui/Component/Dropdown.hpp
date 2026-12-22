#pragma once

#include "exftxui/Element/Option.hpp"
#include "exftxui/Helper/Assert.hpp"
#include "exftxui/State/Dropdown.hpp"
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

// Stateless dropdown view. Closed: a bordered header showing the committed
// value. Open: the header plus a scrollable option list below it. The header
// and entries reflect their own hit boxes for mouse interaction.
inline ftxui::Element renderDropdown(const DropdownState &state)
{
    const auto &selection = state.getSelection();
    const auto count      = selection.size();
    assert(count > 0, "Can not render a Dropdown without options");

    using namespace ftxui;

    auto selected  = selection.getSelectedLabel();
    Element header = hbox({
        text(selected.empty() ? " " : selected) | bold,
        text(state.isOpen() ? "  ▲" : "  ▼"),
    });

    if (!state.isOpen())
        return (header | border) | reflect(state.headerBox());

    Elements rows;
    const auto cursor = std::clamp(state.getCursor(), 0, count - 1);
    for (int i = 0; i < count; ++i)
        rows.push_back(renderStateLessOption(OptionMode::choice, selection.getEntry(i), false, i == cursor) |
                       reflect(selection.entryBox(i)));

    return vbox({
               header | reflect(state.headerBox()),
               separator(),
               vbox(std::move(rows)) | frame | vscroll_indicator | size(HEIGHT, LESS_THAN, 8),
           }) |
           border;
}

} // namespace exftxui
