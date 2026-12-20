#pragma once

#include "exftxui/Element/Input.hpp"
#include "exftxui/State/Input.hpp"
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

// Stateless single-line input view. Wrap the result in `border` (and optionally
// `xflex`) when embedding it in a form. The reflected box enables mouse focus
// and cursor placement.
inline ftxui::Element renderInput(const InputState &state)
{
    return renderStateLessInput(state.getContent(), state.getCursor(), state.getPlaceholder(), state.isFocused()) |
           ftxui::reflect(state.box());
}

} // namespace exftxui
