#pragma once

#include <ftxui/screen/box.hpp>
#include <string>
#include <string_view>
#include <utility>

namespace exftxui
{

class CheckboxState
{
public:
    CheckboxState() = default;

    explicit CheckboxState(std::string label, bool checked = false)
        : m_label(std::move(label)), m_checked(checked)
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

    bool isChecked() const noexcept
    {
        return m_checked;
    }

    void setChecked(bool checked) noexcept
    {
        m_checked = checked;
    }

    void toggle() noexcept
    {
        m_checked = !m_checked;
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

    // Geometry updated by renderCheckbox() through ftxui::reflect().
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
    bool m_checked{};
    bool m_focused{};
    mutable ftxui::Box m_box{1, 0, 1, 0};
};

} // namespace exftxui
