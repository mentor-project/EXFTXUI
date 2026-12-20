#pragma once

#include "exftxui/State/Toggle.hpp"
#include <initializer_list>
#include <span>
#include <string>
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
    ConfirmDialogState()
    {
        setOptions({"OK", "Cancel"});
    }

    explicit ConfirmDialogState(std::initializer_list<std::string_view> options)
    {
        if (options.size() == 0)
            setOptions({"OK", "Cancel"});
        else
            setOptions(options);
    }

    ConfirmDialogState(std::string title, std::string message)
        : m_title(std::move(title)), m_message(std::move(message))
    {
        setOptions({"OK", "Cancel"});
    }

    ConfirmDialogState(std::string title, std::string message, std::initializer_list<std::string_view> options)
        : m_title(std::move(title)), m_message(std::move(message))
    {
        if (options.size() == 0)
            setOptions({"OK", "Cancel"});
        else
            setOptions(options);
    }

    const std::string &getTitle() const noexcept
    {
        return m_title;
    }

    void setTitle(std::string title)
    {
        m_title = std::move(title);
    }

    const std::string &getMessage() const noexcept
    {
        return m_message;
    }

    void setMessage(std::string message)
    {
        m_message = std::move(message);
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
    std::string m_title;
    std::string m_message;
    ToggleState m_selection;
    ConfirmDialogResult m_result{ConfirmDialogResult::none};
};

} // namespace exftxui
