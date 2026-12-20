#pragma once

#include <algorithm>
#include <cstddef>
#include <ftxui/dom/elements.hpp>
#include <string_view>

namespace exftxui
{

namespace detail
{

inline bool isInputContinuation(char c) noexcept
{
    return (static_cast<unsigned char>(c) & 0xC0u) == 0x80u;
}

inline std::size_t inputNextBoundary(std::string_view text, std::size_t pos) noexcept
{
    if (pos >= text.size())
        return text.size();
    ++pos;
    while (pos < text.size() && isInputContinuation(text[pos]))
        ++pos;
    return pos;
}

} // namespace detail

// Stateless single-line input view. `cursor` is a byte offset into `content`.
// When focused, the glyph under the cursor (or a trailing space at the end) is
// highlighted and marked with `focus`, so wrapping the input in `xframe` keeps
// the cursor visible while scrolling horizontally.
inline ftxui::Element renderStateLessInput(std::string_view content,
                                           std::size_t cursor,
                                           std::string_view placeholder = {},
                                           bool focused                 = false)
{
    using namespace ftxui;

    if (content.empty())
    {
        if (!focused)
            return text(placeholder) | dim;
        if (placeholder.empty())
            return text(" ") | inverted | focus;
        const std::size_t first_end = detail::inputNextBoundary(placeholder, 0);
        return hbox({
            text(placeholder.substr(0, first_end)) | inverted | focus,
            text(placeholder.substr(first_end)) | dim,
        });
    }

    if (cursor > content.size())
        cursor = content.size();
    while (cursor > 0 && cursor < content.size() && detail::isInputContinuation(content[cursor]))
        --cursor;

    if (!focused)
        return text(content);

    Elements parts;
    if (cursor > 0)
        parts.push_back(text(content.substr(0, cursor)));

    if (cursor < content.size())
    {
        const std::size_t glyph_end = detail::inputNextBoundary(content, cursor);
        parts.push_back(text(content.substr(cursor, glyph_end - cursor)) | inverted | focus);
        if (glyph_end < content.size())
            parts.push_back(text(content.substr(glyph_end)));
    }
    else
    {
        parts.push_back(text(" ") | inverted | focus);
    }

    return hbox(std::move(parts)) | xframe;
}

} // namespace exftxui
