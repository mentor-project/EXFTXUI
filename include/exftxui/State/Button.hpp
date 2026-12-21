#pragma once

#include <ftxui/screen/box.hpp>
#include <string_view>

namespace exftxui
{

// Explicit state of a push button. Activation is recorded as a pending press
// flag that the caller consumes with `consumePress()`, so stateless event
// handlers do not need to own callbacks.
class ButtonState
{
public:
    ButtonState() = default;

    explicit ButtonState(std::string_view label, bool disabled = false)
        : m_label(label.data()), m_disabled(disabled)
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

    bool isDisabled() const noexcept
    {
        return m_disabled;
    }

    void setDisabled(bool disabled) noexcept
    {
        if (disabled)
            m_pendingPress = false;
        m_disabled = disabled;
    }

    bool isPressed() const noexcept
    {
        return m_pendingPress;
    }

    void press() noexcept
    {
        if (!m_disabled)
            m_pendingPress = true;
    }

    bool consumePress() noexcept
    {
        const bool pressed = m_pendingPress;
        m_pendingPress     = false;
        return pressed;
    }

    // Geometry updated by renderButton() through ftxui::reflect() and used by
    // mouse hit-testing. Starts empty so events before the first render miss.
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
    bool m_focused{};
    bool m_disabled{};
    bool m_pendingPress{};
    mutable ftxui::Box m_box{1, 0, 1, 0};
};

} // namespace exftxui
