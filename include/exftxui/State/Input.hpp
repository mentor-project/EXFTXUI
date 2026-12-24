#pragma once

#include <algorithm>
#include <cstddef>
#include <ftxui/screen/box.hpp>
#include <string>
#include <string_view>
#include <utility>

namespace exftxui
{

// Explicit state of a single-line text input: the content itself never contains
// newlines, while renderInput() wraps it visually to the width of the layout.
// The cursor is a byte offset into `content` and always sits on a UTF-8 code
// point boundary.
class InputState
{
public:
    InputState() = default;

    InputState(std::string content, std::string_view placeholder = {})
        : m_content(std::move(content)),
          m_cursor(m_content.size()),
          m_placeholder(placeholder)
    {
    }

    std::string_view getContent() const noexcept
    {
        return m_content;
    }

    void setContent(std::string content)
    {
        m_content = std::move(content);
        m_cursor  = m_content.size();
    }

    std::string_view getPlaceholder() const noexcept
    {
        return m_placeholder;
    }

    void setPlaceholder(std::string_view placeholder)
    {
        m_placeholder = placeholder;
    }

    std::size_t getCursor() const noexcept
    {
        return m_cursor;
    }

    void setCursor(std::size_t cursor) noexcept
    {
        if (cursor > m_content.size())
            cursor = m_content.size();
        while (cursor > 0 && cursor < m_content.size() && isContinuation(m_content[cursor]))
            --cursor;
        m_cursor = cursor;
    }

    void moveCursor(int delta) noexcept
    {
        if (delta < 0)
        {
            while (delta < 0)
            {
                if (m_cursor == 0)
                    break;
                m_cursor = prevBoundary(m_content, m_cursor);
                ++delta;
            }
            return;
        }
        while (delta > 0)
        {
            if (m_cursor >= m_content.size())
                break;
            m_cursor = nextBoundary(m_content, m_cursor);
            --delta;
        }
    }

    void moveCursorToStart() noexcept
    {
        m_cursor = 0;
    }

    void moveCursorToEnd() noexcept
    {
        m_cursor = m_content.size();
    }

    // Insert `text` at the cursor. Control characters (including newlines) are
    // dropped because the input is single-line. Returns true when text was
    // inserted.
    bool insert(std::string_view text)
    {
        std::string filtered;
        filtered.reserve(text.size());
        for (std::size_t pos = 0; pos < text.size();)
        {
            if (isContinuation(text[pos]))
            {
                ++pos;
                continue;
            }
            const std::size_t next = nextBoundary(text, pos);
            const unsigned char c  = static_cast<unsigned char>(text[pos]);
            const bool control     = next == pos + 1 && (c < 0x20u || c == 0x7Fu);
            if (!control)
                filtered.append(text.substr(pos, next - pos));
            pos = next;
        }
        if (filtered.empty())
            return false;
        m_content.insert(m_cursor, filtered);
        m_cursor += filtered.size();
        return true;
    }

    bool backspace() noexcept
    {
        if (m_cursor == 0)
            return false;
        const std::size_t prev = prevBoundary(m_content, m_cursor);
        m_content.erase(prev, m_cursor - prev);
        m_cursor = prev;
        return true;
    }

    bool deleteForward() noexcept
    {
        if (m_cursor >= m_content.size())
            return false;
        const std::size_t next = nextBoundary(m_content, m_cursor);
        m_content.erase(m_cursor, next - m_cursor);
        return true;
    }

    bool eraseRange(std::size_t begin, std::size_t end) noexcept
    {
        if (begin > end)
            std::swap(begin, end);
        if (begin >= m_content.size())
            return false;
        end = std::min(end, m_content.size());
        if (begin == end)
            return false;
        m_content.erase(begin, end - begin);
        const std::size_t removed = end - begin;
        if (m_cursor >= end)
            m_cursor -= removed;
        else if (m_cursor > begin)
            m_cursor = begin;
        return true;
    }

    void clear() noexcept
    {
        m_content.clear();
        m_cursor = 0;
    }

    bool empty() const noexcept
    {
        return m_content.empty();
    }

    std::size_t size() const noexcept
    {
        return m_content.size();
    }

    bool isFocused() const noexcept
    {
        return m_focused;
    }

    void setFocused(bool focused) noexcept
    {
        m_focused = focused;
    }

    void focus() noexcept
    {
        m_focused = true;
    }

    void blur() noexcept
    {
        m_focused = false;
    }

    static std::size_t nextBoundary(std::string_view text, std::size_t pos) noexcept
    {
        if (pos >= text.size())
            return text.size();
        ++pos;
        while (pos < text.size() && isContinuation(text[pos]))
            ++pos;
        return pos;
    }

    static std::size_t prevBoundary(std::string_view text, std::size_t pos) noexcept
    {
        if (pos == 0)
            return 0;
        if (pos > text.size())
            pos = text.size();
        --pos;
        while (pos > 0 && isContinuation(text[pos]))
            --pos;
        return pos;
    }

    // Geometry of the editable area, updated by renderInput().
    ftxui::Box &box() const noexcept
    {
        return m_box;
    }

    const ftxui::Box &getBox() const noexcept
    {
        return m_box;
    }

private:
    static bool isContinuation(char c) noexcept
    {
        return (static_cast<unsigned char>(c) & 0xC0u) == 0x80u;
    }

    mutable ftxui::Box m_box{1, 0, 1, 0};
    std::string m_content;
    std::size_t m_cursor{};
    std::string_view m_placeholder;
    bool m_focused{};
};

} // namespace exftxui
