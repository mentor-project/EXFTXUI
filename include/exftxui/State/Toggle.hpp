#pragma once

#include <algorithm>
#include <cstddef>
#include <ftxui/screen/box.hpp>
#include <initializer_list>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace exftxui
{

// Explicit state of a horizontal single-selection control (toggle, tab bar,
// dialog option row, ...). The state owns its entries, so callers do not need
// to keep the label storage alive.
class ToggleState
{
public:
    ToggleState() = default;

    explicit ToggleState(std::initializer_list<std::string_view> entries)
    {
        setEntries(entries);
    }

    explicit ToggleState(std::span<const std::string> entries)
    {
        setEntries(entries);
    }

    void setEntries(std::initializer_list<std::string_view> entries)
    {
        m_entries.clear();
        m_entries.reserve(entries.size());
        for (std::string_view entry : entries)
            m_entries.emplace_back(entry);
        m_selected = 0;
        m_entry_boxes.assign(m_entries.size(), ftxui::Box{1, 0, 1, 0});
    }

    void setEntries(std::span<const std::string> entries)
    {
        m_entries.assign(entries.begin(), entries.end());
        m_selected = 0;
        m_entry_boxes.assign(m_entries.size(), ftxui::Box{1, 0, 1, 0});
    }

    void clear() noexcept
    {
        m_entries.clear();
        m_selected = 0;
        m_entry_boxes.clear();
    }

    bool empty() const noexcept
    {
        return m_entries.empty();
    }

    int size() const noexcept
    {
        return static_cast<int>(m_entries.size());
    }

    const std::string &getEntry(int index) const noexcept
    {
        return m_entries[static_cast<std::size_t>(index)];
    }

    int getSelected() const noexcept
    {
        return m_selected;
    }

    void setSelected(int index) noexcept
    {
        if (m_entries.empty())
        {
            m_selected = 0;
            return;
        }
        m_selected = std::clamp(index, 0, size() - 1);
    }

    void moveSelection(int delta) noexcept
    {
        setSelected(m_selected + delta);
    }

    const std::string &getSelectedLabel() const noexcept
    {
        return empty() ? kEmpty : m_entries[static_cast<std::size_t>(m_selected)];
    }

    // Per-entry geometry updated by renderToggle() / renderConfirmDialog().
    ftxui::Box &entryBox(int index) const noexcept
    {
        return m_entry_boxes[static_cast<std::size_t>(index)];
    }

    const ftxui::Box &getEntryBox(int index) const noexcept
    {
        return m_entry_boxes[static_cast<std::size_t>(index)];
    }

    // Returns the index of the entry containing (x, y), or -1.
    int hitTestEntry(int x, int y) const noexcept
    {
        const int count = static_cast<int>(std::min(m_entries.size(), m_entry_boxes.size()));
        for (int i = 0; i < count; ++i)
        {
            if (m_entry_boxes[static_cast<std::size_t>(i)].Contain(x, y))
                return i;
        }
        return -1;
    }

private:
    inline static const std::string kEmpty{};
    std::vector<std::string> m_entries;
    int m_selected{};
    mutable std::vector<ftxui::Box> m_entry_boxes;
};

} // namespace exftxui
