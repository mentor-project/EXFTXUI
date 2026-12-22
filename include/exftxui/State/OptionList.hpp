#pragma once

#include "exftxui/Element/Option.hpp"
#include <algorithm>
#include <ftxui/screen/box.hpp>
#include <span>

namespace exftxui
{

struct OptionEntry
{
    const char *label{};
    bool checked{};
};

class OptionListState
{
public:
    OptionListState() = default;

    void setMode(OptionMode mode) noexcept
    {
        m_mode = mode;
    }

    OptionMode getMode() const noexcept
    {
        return m_mode;
    }

    const OptionEntry &getEntry(int index) const noexcept
    {
        return m_entries[index];
    }

    OptionEntry &getEntry(int index) noexcept
    {
        return m_entries[index];
    }

    int size() const noexcept
    {
        return m_entries.size();
    }

    void clear() noexcept
    {
        m_entries.clear();
        m_cursor = 0;
        m_row_boxes.clear();
        m_activatedIndex = -1;
    }

    void setEntries(std::span<const std::string> labels)
    {
        m_entries.clear();
        m_entries.reserve(labels.size());
        for (auto &label : labels)
            m_entries.push_back({label.data(), false});
        m_cursor = 0;
        m_row_boxes.assign(m_entries.size(), ftxui::Box{1, 0, 1, 0});
        m_activatedIndex = -1;
        if (m_mode == OptionMode::single && !m_entries.empty())
            m_entries.front().checked = true;
    }

    int getCursor() const noexcept
    {
        return m_cursor;
    }

    void setCursor(int index) noexcept
    {
        if (m_entries.empty())
        {
            m_cursor = 0;
            return;
        }
        m_cursor = std::clamp(index, 0, size() - 1);
    }

    void moveCursor(int delta) noexcept
    {
        setCursor(m_cursor + delta);
    }

    // Space: make the focused entry the only checked one (single) or toggle it
    // (multiple). Choice lists have nothing to check.
    void toggleCursor() noexcept
    {
        if (m_entries.empty())
            return;
        if (m_mode == OptionMode::single)
        {
            const auto sz = size();
            for (int i = 0; i < sz; ++i)
                m_entries[i].checked = (i == m_cursor);
        }
        else if (m_mode == OptionMode::multiple)
        {
            m_entries[m_cursor].checked = !m_entries[m_cursor].checked;
        }
    }

    std::uint32_t checkedMask() const noexcept
    {
        std::uint32_t mask = 0;
        const int count    = std::min(size(), 32);
        for (int i = 0; i < count; ++i)
        {
            if (m_entries[i].checked)
                mask |= 1u << i;
        }
        return mask;
    }

    // Restores the checked flags from a mask previously produced by
    // checkedMask(). Bits beyond the number of entries are ignored. In single
    // mode all bits are applied literally, so pass a mask with one bit set.
    void setCheckedMask(std::uint32_t mask) noexcept
    {
        const int count = std::min(size(), 32);
        for (int i = 0; i < count; ++i)
            m_entries[i].checked = (mask >> i) & 1u;
    }

    // Activation is recorded as a pending entry index, mirroring
    // ButtonState's pending press flag. The caller consumes it via
    // `consumeActivated(int &)` (the index is passed out by reference).
    void activateCursor() noexcept
    {
        if (!m_entries.empty())
            m_activatedIndex = m_cursor;
    }

    bool isActivated() const noexcept
    {
        return m_activatedIndex >= 0;
    }

    bool consumeActivated(int &index) noexcept
    {
        if (m_activatedIndex < 0)
            return false;
        index            = m_activatedIndex;
        m_activatedIndex = -1;
        return true;
    }

    void clearActivated() noexcept
    {
        m_activatedIndex = -1;
    }

    // Per-row geometry updated by renderOptionList() through ftxui::reflect().
    ftxui::Box &rowBox(int index) const noexcept
    {
        return m_row_boxes[static_cast<std::size_t>(index)];
    }

    const ftxui::Box &getRowBox(int index) const noexcept
    {
        return m_row_boxes[static_cast<std::size_t>(index)];
    }

    // Returns the index of the row containing (x, y), or -1.
    int hitTestRow(int x, int y) const noexcept
    {
        const int count = static_cast<int>(std::min(m_entries.size(), m_row_boxes.size()));
        for (int i = 0; i < count; ++i)
        {
            if (m_row_boxes[static_cast<std::size_t>(i)].Contain(x, y))
                return i;
        }
        return -1;
    }

private:
    OptionMode m_mode{};
    std::vector<OptionEntry> m_entries;
    int m_cursor{};
    int m_activatedIndex{-1};
    mutable std::vector<ftxui::Box> m_row_boxes;
};

} // namespace exftxui
