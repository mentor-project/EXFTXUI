#pragma once

#include "exftxui/Element/Input.hpp"
#include "exftxui/State/Input.hpp"

namespace exftxui
{

// Stateless input view. The text wraps to the width of the box assigned by the
// surrounding layout, so the height grows with the wrapped lines; the element
// can shrink in `hbox` layouts. Wrap the result in `border` (and optionally
// `xflex`) when embedding it in a form. The reflected box enables mouse focus
// and cursor placement (including on wrapped rows).
inline ftxui::Element renderInput(const InputState &state)
{
    return renderStateLessInput(state.getContent(), state.getCursor(), state.getPlaceholder(), state.isFocused()) |
           ftxui::reflect(state.box());
}

} // namespace exftxui
