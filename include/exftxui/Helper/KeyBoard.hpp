#pragma once

#include <ftxui/component/event.hpp>
#include <utility>

namespace exftxui
{

inline bool isKeyConfirm(const ftxui::Event &event)
{
    return event == ftxui::Event::Return;
}

inline bool isKeyPress(const ftxui::Event &event)
{
    return isKeyConfirm(event) || event == ftxui::Event::Character(' ');
}

inline bool isKeyExit(const ftxui::Event &event)
{
    return event == ftxui::Event::Escape;
}

inline bool isKeyLeft(const ftxui::Event &event)
{
    using namespace ftxui;
    return event == Event::ArrowLeft || event == Event::A || event == Event::a || event == Event::H || event == Event::h;
}

inline bool isKeyRight(const ftxui::Event &event)
{
    using namespace ftxui;
    return event == Event::ArrowRight || event == Event::D || event == Event::d || event == Event::L || event == Event::l;
}

inline bool isKeyUp(const ftxui::Event &event)
{
    using namespace ftxui;
    return event == Event::ArrowUp || event == Event::W || event == Event::w || event == Event::K || event == Event::k;
}

inline bool isKeyDown(const ftxui::Event &event)
{
    using namespace ftxui;
    return event == Event::ArrowDown || event == Event::S || event == Event::s || event == Event::J || event == Event::j;
}

} // namespace exftxui
