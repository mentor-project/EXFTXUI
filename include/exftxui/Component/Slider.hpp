#pragma once

#include "exftxui/Element/Slider.hpp"
#include "exftxui/State/Slider.hpp"
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

// Stateless slider view. The bar expands along the available width. The
// reflected box enables click/drag interaction.
inline ftxui::Element renderSlider(const SliderState &state)
{
    return renderStateLessSlider(state.getRatio(), state.isFocused()) | ftxui::reflect(state.box());
}

} // namespace exftxui
