#pragma once

#include <ftxui/screen/box.hpp>
#include <string>
#include <string_view>
#include <utility>

namespace exftxui
{

class CollapsibleState
{
public:
    CollapsibleState() = default;

    explicit CollapsibleState(std::string label, bool expanded = false)
        : m_label(std::move(label)), m_expanded(expanded)
    {
    }

    const std::string &getLabel() const noexcept
    {
        return m_label;
    }

    void setLabel(std::string label)
    {
        m_label = std::move(label);
    }

    bool isExpanded() const noexcept
    {
        return m_expanded;
    }

    void setExpanded(bool expanded) noexcept
    {
        m_expanded = expanded;
    }

    void toggle() noexcept
    {
        m_expanded = !m_expanded;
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

    // Geometry of the clickable header, updated by renderCollapsibleHeader().
    ftxui::Box &box() const noexcept
    {
        return m_box;
    }

    const ftxui::Box &getBox() const noexcept
    {
        return m_box;
    }

private:
    std::string m_label;
    bool m_expanded{};
    bool m_focused{};
    mutable ftxui::Box m_box{1, 0, 1, 0};
};

} // namespace exftxui
