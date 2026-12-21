#pragma once

#include "exftxui/State/Toggle.hpp"
#include <span>
#include <string>
#include <initializer_list>
#include <string_view>
#include <utility>

namespace exftxui
{

enum class ConfirmDialogResult
{
    none,
    confirmed,
    cancelled,
};

// Explicit state of a confirmation dialog. The option row lives in an
// embedded ToggleState exposed by reference through getSelection(), so option
// and cursor operations are not duplicated here. `result` records the user's
// decision without needing callbacks; call `resetResult()` before reusing the
// dialog.
class ConfirmDialogState
{
public:
    ConfirmDialogState() = default;

    explicit ConfirmDialogState(std::string_view title, std::initializer_list<std::string_view> options) : m_title(title.data())
    {
        setOptions(options);
    }

    explicit ConfirmDialogState(std::string_view title, std::span<const std::string> options) : m_title(title.data())
    {
        setOptions(options);
    }

    std::string_view getTitle() const noexcept
    {
        return m_title;
    }

    void setTitle(std::string_view title)
    {
        m_title = title.data();
    }

    void setOptions(std::initializer_list<std::string_view> options)
    {
        m_selection.setEntries(options);
        m_result = ConfirmDialogResult::none;
    }

    void setOptions(std::span<const std::string> options)
    {
        m_selection.setEntries(options);
        m_result = ConfirmDialogResult::none;
    }

    // Option entries, selection/cursor and entry hit boxes are owned by the
    // embedded ToggleState and accessed through this reference.
    ToggleState &getSelection() noexcept
    {
        return m_selection;
    }

    const ToggleState &getSelection() const noexcept
    {
        return m_selection;
    }

    ConfirmDialogResult getResult() const noexcept
    {
        return m_result;
    }

    bool isConfirmed() const noexcept
    {
        return m_result == ConfirmDialogResult::confirmed;
    }

    bool isCancelled() const noexcept
    {
        return m_result == ConfirmDialogResult::cancelled;
    }

    bool isPending() const noexcept
    {
        return m_result == ConfirmDialogResult::none;
    }

    void confirm() noexcept
    {
        if (!m_selection.empty())
            m_result = ConfirmDialogResult::confirmed;
    }

    void cancel() noexcept
    {
        m_result = ConfirmDialogResult::cancelled;
    }

    void resetResult() noexcept
    {
        m_result = ConfirmDialogResult::none;
    }

private:
    const char *m_title;
    ToggleState m_selection;
    ConfirmDialogResult m_result{ConfirmDialogResult::none};
};

} // namespace exftxui
