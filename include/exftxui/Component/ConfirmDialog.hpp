#pragma once

#include "exftxui/Element/Button.hpp"
#include "exftxui/Element/WrappedText.hpp"
#include "exftxui/State/ConfirmDialog.hpp"
#include <algorithm>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace exftxui
{

namespace detail
{

inline ftxui::Element renderConfirmDialogImpl(const ConfirmDialogState &state,
                                              std::string_view title,
                                              std::string_view message)
{
    using namespace ftxui;

    Elements content;
    if (!title.empty())
        content.push_back(text(title) | bold | center);
    if (!message.empty())
        content.push_back(wrappedtext(message) | center);

    const ToggleState &selection = state.getSelection();
    Elements options;
    const int count  = selection.size();
    const int cursor = std::clamp(selection.getSelected(), 0, std::max(0, count - 1));
    options.reserve(static_cast<std::size_t>(std::max(0, count)) * 2);
    for (int i = 0; i < count; ++i)
    {
        if (i > 0)
            options.push_back(text("  "));
        // Dialog options are a horizontal row with highlight only: the focused
        // entry uses bold + inverted and no prefix is added.
        options.push_back(renderStateLessButton(selection.getEntry(i), i == cursor) | reflect(selection.entryBox(i)));
    }

    if (!content.empty() && !options.empty())
        content.push_back(separatorLight());
    if (!options.empty())
        content.push_back(hbox(std::move(options)) | hcenter);

    return vbox(std::move(content)) | border;
}

} // namespace detail

// Stateless confirmation dialog view built from an explicit ConfirmDialogState.
// Title and message come from the state; the options are laid out horizontally
// and only the focused option is highlighted (no prefix).
inline ftxui::Element renderConfirmDialog(const ConfirmDialogState &state)
{
    return detail::renderConfirmDialogImpl(state, state.getTitle(), state.getMessage());
}

// Same as above with an explicit title/message overriding the state's strings.
inline ftxui::Element renderConfirmDialog(const ConfirmDialogState &state,
                                          std::string_view title,
                                          std::string_view message)
{
    return detail::renderConfirmDialogImpl(state, title, message);
}

} // namespace exftxui
