#pragma once

#include "exftxui/State/Collapsible.hpp"
#include <ftxui/dom/elements.hpp>
#include <string_view>
#include <utility>

namespace exftxui
{

// Stateless header of a collapsible section (▾ expanded / ▸ collapsed). The
// reflected box enables mouse toggling.
inline ftxui::Element renderCollapsibleHeader(const CollapsibleState &state)
{
    using namespace ftxui;

    Element header = hbox({
        text(state.isExpanded() ? "▾ " : "▸ "),
        text(state.getLabel()),
    });
    if (state.isFocused())
        header = header | bold | inverted | focus;
    return header | reflect(state.box());
}

// Stateless collapsible view. `content` is only shown while expanded.
inline ftxui::Element renderCollapsible(const CollapsibleState &state, ftxui::Element content)
{
    using namespace ftxui;

    if (!state.isExpanded())
        return renderCollapsibleHeader(state);
    return vbox({renderCollapsibleHeader(state), std::move(content)});
}

} // namespace exftxui
