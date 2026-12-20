#pragma once

#include "exftxui/Element/Button.hpp"
#include "exftxui/State/Button.hpp"
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

// Stateless button view. Focused buttons are highlighted; disabled buttons are
// dimmed. The reflected box enables mouse activation.
inline ftxui::Element renderButton(const ButtonState &state)
{
    return renderStateLessButton(state.getLabel(), state.isFocused(), state.isDisabled()) | ftxui::reflect(state.box());
}

} // namespace exftxui
