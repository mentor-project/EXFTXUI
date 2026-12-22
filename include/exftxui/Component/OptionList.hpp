#pragma once

#include "exftxui/Helper/Assert.hpp"
#include "exftxui/State/OptionList.hpp"

namespace exftxui
{

// Stateless view of an option list. The focused entry carries `focus` so that
// it is scrolled into view when the result is wrapped in `frame`. Each row
// reflects its own hit box so clicking a row selects it.
inline ftxui::Element renderOptionList(const OptionListState &state)
{
    const auto count = state.size();
    assert(count > 0, "Can not render a OptionList without options");

    using namespace ftxui;
    Elements rows;
    rows.reserve(state.size());

    const auto cursor = std::clamp(state.getCursor(), 0, count - 1);
    for (int i = 0; i < count; ++i)
    {
        const auto &entry  = state.getEntry(i);
        const auto focused = (i == cursor);
        rows.push_back(renderStateLessOption(state.getMode(), entry.label, entry.checked, focused) |
                       reflect(state.rowBox(i)));
    }

    return vbox(std::move(rows));
}

} // namespace exftxui
