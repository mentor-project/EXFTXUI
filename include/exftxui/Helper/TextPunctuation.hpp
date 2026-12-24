#pragma once

#include <string_view>

namespace exftxui::detail
{

inline bool isOpeningPunct(std::string_view glyph) noexcept
{
    static constexpr std::string_view kPuncts[] = {
        "（",
        "【",
        "《",
        "「",
        "『",
        "〈",
        "〔",
        "［",
        "｛",
        "“",
        "‘",
        "(",
        "[",
        "{",
    };
    for (const auto punct : kPuncts)
    {
        if (glyph == punct)
            return true;
    }
    return false;
}

inline bool isClosingPunct(std::string_view glyph) noexcept
{
    static constexpr std::string_view kPuncts[] = {
        "，",
        "。",
        "、",
        "；",
        "：",
        "？",
        "！",
        "）",
        "】",
        "》",
        "」",
        "』",
        "〉",
        "〕",
        "］",
        "｝",
        "”",
        "’",
        ")",
        "]",
        "}",
        ",",
        ";",
        ":",
        "!",
        "?",
    };
    for (const auto punct : kPuncts)
    {
        if (glyph == punct)
            return true;
    }
    return false;
}

} // namespace exftxui::detail
