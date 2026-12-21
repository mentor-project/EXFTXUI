#pragma once

#include <ftxui/screen/box.hpp>
#include <string_view>

namespace exftxui
{

class CheckboxState
{
public:
    CheckboxState() = default;

    explicit CheckboxState(std::string_view label, bool checked = false)
        : m_label(label.data()), m_checked(checked)
    {
    }

    std::string_view getLabel() const noexcept
    {
        return m_label;
    }

    void setLabel(std::string_view label)
    {
        m_label = label.data();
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
    const char *m_label;
    bool m_checked{};
    bool m_focused{};
    mutable ftxui::Box m_box{1, 0, 1, 0};
};

} // namespace exftxui
