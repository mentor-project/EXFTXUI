#pragma once

#include "exftxui/Element/WrappedText.hpp"
#include "exftxui/Helper/Assert.hpp"
#include <ftxui/dom/elements.hpp>

namespace exftxui
{

enum class OptionMode
{
    unspec,   // unspecified
    choice,   // plain selectable entry, cursor only
    single,   // radio button, exactly one entry is checked
    multiple, // checkbox, entries are checked independently
};

inline std::string_view getStateLessOptionPrefix(OptionMode mode, bool checked, bool focused)
{
    switch (mode)
    {
    case OptionMode::choice:
        return focused ? "> " : "  ";
    case OptionMode::single:
        return checked ? "◉ " : "○ ";
    case OptionMode::multiple:
        return checked ? "▣ " : "☐ ";
    default:
        assert("OptionMode unspecified!");
    }
    return {};
}

inline ftxui::Element renderStateLessOption(OptionMode mode, std::string_view optext, bool checked, bool focused)
{
    using namespace ftxui;
    auto row = hbox({text(getStateLessOptionPrefix(mode, checked, focused)),
                     wrappedtext(optext) | flex});
    if (focused)
        row = row | bold | inverted | focus;
    return row;
}

} // namespace exftxui
