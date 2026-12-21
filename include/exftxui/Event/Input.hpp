#pragma once

#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/State/Input.hpp"
#include <algorithm>
#include <cstddef>
#include <ftxui/component/event.hpp>
#include <ftxui/screen/string.hpp>
#include <string_view>

namespace exftxui
{

namespace detail
{

inline bool isInputWordCodepoint(std::string_view content, std::size_t pos) noexcept
{
    if (pos >= content.size())
        return false;
    const unsigned char c = static_cast<unsigned char>(content[pos]);
    if (c >= 0x80u)
        return true; // treat non-ASCII (CJK, ...) as word characters
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

inline std::size_t inputWordLeftPos(const InputState &state) noexcept
{
    const std::string &content = state.getContent();
    std::size_t pos            = state.getCursor();
    while (pos > 0)
    {
        const std::size_t prev = InputState::prevBoundary(content, pos);
        if (isInputWordCodepoint(content, prev))
            break;
        pos = prev;
    }
    while (pos > 0)
    {
        const std::size_t prev = InputState::prevBoundary(content, pos);
        if (!isInputWordCodepoint(content, prev))
            break;
        pos = prev;
    }
    return pos;
}

inline std::size_t inputWordRightPos(const InputState &state) noexcept
{
    const std::string &content = state.getContent();
    std::size_t pos            = state.getCursor();
    while (pos < content.size() && !isInputWordCodepoint(content, pos))
        pos = InputState::nextBoundary(content, pos);
    while (pos < content.size() && isInputWordCodepoint(content, pos))
        pos = InputState::nextBoundary(content, pos);
    return pos;
}

inline std::size_t inputCursorAtColumn(const InputState &state, int column) noexcept
{
    const std::string &content = state.getContent();
    if (column <= 0)
        return 0;
    std::size_t pos = 0;
    int current     = 0;
    while (pos < content.size())
    {
        const std::size_t next = InputState::nextBoundary(content, pos);
        const std::string_view glyph(content.data() + pos, next - pos);
        const int width = ftxui::string_width(glyph);
        if (column < current + width)
        {
            if (width > 1 && column - current > width / 2)
                pos = next;
            break;
        }
        current += width;
        pos = next;
    }
    return pos;
}

} // namespace detail

// Pure editing state transition for a single-line text input. Supports
// characters, Backspace/Delete, arrow keys, word navigation with
// Ctrl/Alt+Left/Right, Ctrl+W/Alt+Backspace, Alt+Delete, Home/End, Ctrl+A/E,
// and left-click focus/cursor placement inside the reflected input box.
inline bool handleInputEvent(InputState &state, const ftxui::Event &e) noexcept
{
    if (e.is_mouse())
    {
        if (!isLeftMousePress(e))
            return false;
        const ftxui::Mouse &mouse = getMouse(e);
        const ftxui::Box &box     = state.getBox();
        if (!box.Contain(mouse.x, mouse.y))
            return false;
        state.focus();
        state.setCursor(detail::inputCursorAtColumn(state, mouse.x - box.x_min));
        return true;
    }

    if (e.is_character())
        return state.insert(e.character());

    if (e == ftxui::Event::Backspace || e == ftxui::Event::CtrlH)
        return state.backspace();

    if (e == ftxui::Event::Delete)
        return state.deleteForward();

    if (e == ftxui::Event::BackspaceAlt || e == ftxui::Event::AltBackspace || e == ftxui::Event::CtrlW)
    {
        const std::size_t target = detail::inputWordLeftPos(state);
        return state.eraseRange(target, state.getCursor());
    }

    if (e == ftxui::Event::CtrlU)
        return state.eraseRange(0, state.getCursor());

    if (e == ftxui::Event::DeleteAlt || e == ftxui::Event::DeleteCtrl || e == ftxui::Event::AltD)
    {
        const std::size_t target = detail::inputWordRightPos(state);
        return state.eraseRange(state.getCursor(), target);
    }

    if (e == ftxui::Event::ArrowLeft)
    {
        if (state.getCursor() == 0)
            return false;
        state.moveCursor(-1);
        return true;
    }

    if (e == ftxui::Event::ArrowRight)
    {
        if (state.getCursor() >= state.getContent().size())
            return false;
        state.moveCursor(1);
        return true;
    }

    if (e == ftxui::Event::ArrowLeftCtrl || e == ftxui::Event::ArrowLeftAlt || e == ftxui::Event::AltB)
    {
        const std::size_t target = detail::inputWordLeftPos(state);
        if (target == state.getCursor())
            return false;
        state.setCursor(target);
        return true;
    }

    if (e == ftxui::Event::ArrowRightCtrl || e == ftxui::Event::ArrowRightAlt || e == ftxui::Event::AltF)
    {
        const std::size_t target = detail::inputWordRightPos(state);
        if (target == state.getCursor())
            return false;
        state.setCursor(target);
        return true;
    }

    if (e == ftxui::Event::Home || e == ftxui::Event::CtrlA)
    {
        state.moveCursorToStart();
        return true;
    }

    if (e == ftxui::Event::End || e == ftxui::Event::CtrlE)
    {
        state.moveCursorToEnd();
        return true;
    }

    return false;
}

} // namespace exftxui
