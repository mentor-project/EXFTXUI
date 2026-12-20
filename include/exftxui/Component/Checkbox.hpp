#pragma once

#include "exftxui/Element/Option.hpp"
#include "exftxui/State/Checkbox.hpp"
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

// Stateless checkbox view. Reuses the shared multiple-choice option element
// (▣ / ☐ prefix, focused row highlighted). The reflected box enables mouse
// toggle.
inline ftxui::Element renderCheckbox(const CheckboxState &state)
{
    return renderStateLessOption(OptionMode::multiple, state.getLabel(), state.isChecked(), state.isFocused()) |
           ftxui::reflect(state.box());
}

} // namespace exftxui
