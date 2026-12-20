#pragma once

#include "exftxui/State/Toggle.hpp"
#include <algorithm>
#include <ftxui/screen/box.hpp>
#include <initializer_list>
#include <span>
#include <string_view>

namespace exftxui
{

// Explicit state of a dropdown menu. Entries, the committed selection and the
// entry hit boxes live in an embedded ToggleState exposed by reference through
// getSelection(). DropdownState only adds the open/closed state, the
// highlight cursor used while open, and the header hit box.
class DropdownState
{
public:
    DropdownState() = default;

    explicit DropdownState(std::initializer_list<std::string_view> entries)
    {
        setEntries(entries);
    }

    explicit DropdownState(std::span<const std::string> entries)
    {
        setEntries(entries);
    }

    void setEntries(std::initializer_list<std::string_view> entries)
    {
        m_selection.setEntries(entries);
        m_cursor     = 0;
        m_open       = false;
        m_header_box = ftxui::Box{1, 0, 1, 0};
    }

    void setEntries(std::span<const std::string> entries)
    {
        m_selection.setEntries(entries);
        m_cursor     = 0;
        m_open       = false;
        m_header_box = ftxui::Box{1, 0, 1, 0};
    }

    void clear() noexcept
    {
        m_selection.clear();
        m_cursor     = 0;
        m_open       = false;
        m_header_box = ftxui::Box{1, 0, 1, 0};
    }

    ToggleState &getSelection() noexcept
    {
        return m_selection;
    }

    const ToggleState &getSelection() const noexcept
    {
        return m_selection;
    }

    int getCursor() const noexcept
    {
        return m_cursor;
    }

    void setCursor(int index) noexcept
    {
        if (m_selection.empty())
        {
            m_cursor = 0;
            return;
        }
        m_cursor = std::clamp(index, 0, m_selection.size() - 1);
    }

    void moveCursor(int delta) noexcept
    {
        setCursor(m_cursor + delta);
    }

    bool isOpen() const noexcept
    {
        return m_open;
    }

    void open() noexcept
    {
        m_cursor = m_selection.getSelected();
        m_open   = true;
    }

    void close() noexcept
    {
        m_open = false;
    }

    void toggleOpen() noexcept
    {
        if (m_open)
            close();
        else
            open();
    }

    // Commit the highlighted entry into the ToggleState selection and close
    // the list.
    void commit() noexcept
    {
        if (!m_selection.empty())
            m_selection.setSelected(m_cursor);
        m_open = false;
    }

    // Geometry updated by renderDropdown() through ftxui::reflect().
    ftxui::Box &headerBox() const noexcept
    {
        return m_header_box;
    }

    const ftxui::Box &getHeaderBox() const noexcept
    {
        return m_header_box;
    }

private:
    ToggleState m_selection;
    int m_cursor{};
    bool m_open{};
    mutable ftxui::Box m_header_box{1, 0, 1, 0};
};

} // namespace exftxui
