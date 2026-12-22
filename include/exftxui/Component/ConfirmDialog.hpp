#pragma once

#include "exftxui/Element/Button.hpp"
#include "exftxui/Element/WrappedText.hpp"
#include "exftxui/State/ConfirmDialog.hpp"
#include "exftxui/Helper/Assert.hpp"

namespace exftxui
{

namespace detail
{

inline ftxui::Element renderConfirmDialogImpl(const ConfirmDialogState &state,
                                              std::string_view title)
{
    const auto &selection = state.getSelection();
    const auto count      = selection.size();
    assert(count > 0, "Can not render a ConfirmDialog without options");

    using namespace ftxui;

    Elements content;
    if (!title.empty())
        content.push_back(text(title) | bold | center);

    Elements options;
    const auto cursor = std::clamp(selection.getSelected(), 0, count - 1);
    options.reserve(count * 2);

    options.push_back(renderStateLessButton(selection.getEntry(0), 0 == cursor) | reflect(selection.entryBox(0)));
    for (int i = 1; i < count; ++i)
    {
        options.push_back(text("  "));
        // Dialog options are a horizontal row with highlight only: the focused
        // entry uses bold + inverted and no prefix is added.
        options.push_back(renderStateLessButton(selection.getEntry(i), i == cursor) | reflect(selection.entryBox(i)));
    }

    if (!options.empty())
    {
        if (!content.empty())
            content.push_back(separatorLight());
        content.push_back(hbox(std::move(options)) | hcenter);
    }

    return vbox(std::move(content)) | border;
}

} // namespace detail

// Stateless confirmation dialog view built from an explicit ConfirmDialogState.
// Title and message come from the state; the options are laid out horizontally
// and only the focused option is highlighted (no prefix).
inline ftxui::Element renderConfirmDialog(const ConfirmDialogState &state)
{
    return detail::renderConfirmDialogImpl(state, state.getTitle());
}

// Same as above with an explicit title/message overriding the state's strings.
inline ftxui::Element renderConfirmDialog(const ConfirmDialogState &state,
                                          std::string_view title)
{
    return detail::renderConfirmDialogImpl(state, title);
}

} // namespace exftxui
