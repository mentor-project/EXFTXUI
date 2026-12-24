#pragma once

#include "exftxui/Helper/TextLayout.hpp"
#include <algorithm>
#include <cstddef>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/node.hpp>
#include <ftxui/screen/box.hpp>
#include <ftxui/screen/screen.hpp>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace exftxui
{

namespace detail
{

// Invisible node used to expose the cursor cell to the focus/frame machinery.
class InputCursorMarker : public ftxui::Node
{
public:
    void setCell(int x, int y)
    {
        box_ = ftxui::Box{x, x, y, y};
    }

    void Render(ftxui::Screen &) override
    {
    }
};

// Input element that wraps its text to the width of the box assigned to it.
// The wrapping reflows during the layout iterations, so the height grows (or
// shrinks) to fit the wrapped lines and the result composes with surrounding
// layout containers instead of forcing its natural width on them.
class InputElement : public ftxui::Node
{
public:
    InputElement(std::string_view content,
                 std::size_t cursor,
                 std::string_view placeholder,
                 bool focused)
        : m_content(content),
          m_placeholder(placeholder),
          m_cursor(cursor),
          m_focused(focused)
    {
        if (m_cursor > m_content.size())
            m_cursor = m_content.size();
        while (m_cursor > 0 && m_cursor < m_content.size() && isContinuation(m_content[m_cursor]))
            --m_cursor;

        if (!m_content.empty())
            m_layout = std::make_unique<TextLayout>(m_content);
        else if (!m_placeholder.empty())
            m_layout = std::make_unique<TextLayout>(m_placeholder);

        if (m_layout)
        {
            m_wrap_width = std::max(1, naturalWidth());
            relayout();
        }
    }

    void Check(Status *status) override
    {
        if (status->iteration == 0)
            m_need_iteration = true;
        status->need_iteration |= m_need_iteration;
    }

    void ComputeRequirement() override
    {
        requirement_               = ftxui::Requirement{};
        requirement_.min_x         = naturalWidth();
        const int rows             = totalRows();
        requirement_.min_y         = rows;
        requirement_.flex_shrink_x = 1;
        m_required_rows            = rows;

        if (m_focused)
        {
            const auto &cell             = m_cursor_cell;
            requirement_.focused.enabled = true;
            requirement_.focused.node    = &m_cursor_marker;
            requirement_.focused.box     = ftxui::Box{cell.col, cell.col, cell.row, cell.row};
        }
    }

    void SetBox(ftxui::Box box) override
    {
        ftxui::Node::SetBox(box);
        const int width = std::max(1, box.x_max - box.x_min + 1);

        bool width_changed = false;
        if (width != m_wrap_width)
        {
            m_wrap_width = width;
            if (m_layout)
            {
                relayout();
                width_changed = true;
            }
        }

        const int rows   = totalRows();
        m_need_iteration = width_changed || rows != m_required_rows;
        m_cursor_marker.setCell(box.x_min + m_cursor_cell.col, box.y_min + m_cursor_cell.row);
    }

    void Render(ftxui::Screen &screen) override
    {
        const ftxui::Box visible = ftxui::Box::Intersection(screen.stencil, box_);
        if (visible.IsEmpty())
            return;

        if (m_content.empty() && m_placeholder.empty())
        {
            if (m_focused)
                drawCursorSpace(screen, box_.x_min, box_.y_min, visible);
            return;
        }

        const bool is_placeholder = m_content.empty();
        for (std::size_t row = 0; row < m_lines.size(); ++row)
        {
            const int y = box_.y_min + static_cast<int>(row);
            if (y < visible.y_min || y > visible.y_max)
                continue;

            const TextLine &line = m_lines[row];
            int x                = box_.x_min;
            for (std::size_t i = line.begin; i < line.end; ++i)
            {
                const TextGlyph &glyph = m_layout->glyphs()[i];
                if (glyph.kind == TextGlyph::Kind::newline)
                    continue;
                if (x > box_.x_max)
                    break;

                const bool is_cursor =
                    m_focused && m_cursor_cell.on_glyph && m_cursor_cell.glyph == i;
                drawGlyph(screen, x, y, glyph, is_cursor, is_placeholder && !is_cursor);
                x += glyph.width;
            }
        }

        if (!m_focused)
            return;

        // Cursor at the end of a line, after a newline, or on the virtual row
        // following a line that is filled to the right edge.
        if (!m_cursor_cell.on_glyph)
            drawCursorSpace(screen,
                            box_.x_min + m_cursor_cell.col,
                            box_.y_min + m_cursor_cell.row,
                            visible);
    }

private:
    static bool isContinuation(char c) noexcept
    {
        return (static_cast<unsigned char>(c) & 0xC0u) == 0x80u;
    }

    int naturalWidth() const noexcept
    {
        if (!m_content.empty())
        {
            int width = m_layout ? m_layout->naturalWidth() : 0;
            if (m_focused && m_cursor >= m_content.size())
                ++width;
            return width;
        }
        if (!m_placeholder.empty())
            return m_layout ? m_layout->naturalWidth() : 0;
        return m_focused ? 1 : 0;
    }

    int totalRows() const noexcept
    {
        int rows = (!m_lines.empty()) ? static_cast<int>(m_lines.size()) : 1;
        if (m_cursor_cell.extra_row)
            rows = std::max(rows, m_cursor_cell.row + 1);
        return std::max(rows, 1);
    }

    void relayout()
    {
        if (!m_layout)
            return;
        m_lines = m_layout->wrap(m_wrap_width);
        if (!m_focused)
        {
            m_cursor_cell = TextCursorCell{};
            return;
        }
        if (m_content.empty())
            m_cursor_cell = m_layout->locateCursor(0, m_lines, m_wrap_width, false);
        else
            m_cursor_cell = m_layout->locateCursor(m_cursor, m_lines, m_wrap_width, true);
    }

    void drawGlyph(ftxui::Screen &screen,
                   int x,
                   int y,
                   const TextGlyph &glyph,
                   bool invert,
                   bool dim)
    {
        for (int k = 0; k < glyph.width; ++k)
        {
            const int cx = x + k;
            if (cx < box_.x_min || cx > box_.x_max)
                continue;
            auto &cell     = screen.CellAt(cx, y);
            cell.character = (k == 0) ? glyph.text : std::string{};
            if (invert)
                cell.inverted ^= true;
            if (dim)
                cell.dim = true;
        }
    }

    static void drawCursorSpace(ftxui::Screen &screen,
                                int x,
                                int y,
                                const ftxui::Box &visible)
    {
        if (!visible.Contain(x, y))
            return;
        auto &cell     = screen.CellAt(x, y);
        cell.character = " ";
        cell.inverted ^= true;
    }

    std::string m_content;
    std::string m_placeholder;
    std::size_t m_cursor = 0;
    bool m_focused       = false;

    std::unique_ptr<TextLayout> m_layout;
    std::vector<TextLine> m_lines;
    TextCursorCell m_cursor_cell;
    InputCursorMarker m_cursor_marker;

    int m_wrap_width     = 1;
    int m_required_rows  = 1;
    bool m_need_iteration = true;
};

} // namespace detail

// Stateless input view. The text is wrapped to the width of the box assigned
// to the element, so the height adapts to the number of wrapped lines and the
// input composes with surrounding layouts (borders, hbox, windows, ...).
// `cursor` is a byte offset into `content`. When focused, the glyph under the
// cursor (or a trailing space at the end) is highlighted and marked with
// `focus`, so wrapping the input in `yframe` keeps the cursor visible when the
// available height is constrained.
inline ftxui::Element renderStateLessInput(std::string_view content,
                                           std::size_t cursor,
                                           std::string_view placeholder = {},
                                           bool focused                 = false)
{
    return std::make_shared<detail::InputElement>(content, cursor, placeholder, focused);
}

} // namespace exftxui
