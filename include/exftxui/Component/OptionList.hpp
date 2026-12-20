#pragma once

#include "exftxui/State/OptionList.hpp"
#include <ftxui/dom/elements.hpp>
#include <vector>

namespace exftxui
{

// Stateless view of an option list. The focused entry carries `focus` so that
// it is scrolled into view when the result is wrapped in `frame`. Each row
// reflects its own hit box so clicking a row selects it.
inline ftxui::Element renderOptionList(const OptionListState &state)
{
    using namespace ftxui;

    Elements rows;
    rows.reserve(state.size());

    const auto sz    = state.size();
    const int cursor = std::clamp(state.getCursor(), 0, std::max(0, sz - 1));
    for (int i = 0; i < sz; ++i)
    {
        const auto &entry  = state.getEntry(i);
        const bool focused = (i == cursor);
        rows.push_back(renderStateLessOption(state.getMode(), entry.label, entry.checked, focused) |
                       reflect(state.rowBox(i)));
    }

    return vbox(std::move(rows));
}

} // namespace exftxui
