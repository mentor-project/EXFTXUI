#pragma once

#include "exftxui/Helper/TextPunctuation.hpp"
#include <algorithm>
#include <cstddef>
#include <ftxui/screen/string.hpp>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace exftxui::detail
{

// One display glyph of a UTF-8 string. `begin` / `end` are byte offsets into
// the original string, `width` is the number of terminal cells (1 or 2;
// combining marks are folded into the preceding glyph). `text` holds the
// glyph's UTF-8 bytes, including any combining marks.
struct TextGlyph
{
    enum class Kind
    {
        newline,
        space,
        word,
        wide,
        open,
        close,
    };

    std::size_t begin;
    std::size_t end;
    int width;
    Kind kind;
    std::string text;
};

// A wrapped line as a range of glyph indices `[begin, end)`. A soft or hard
// line break never drops characters; a newline glyph stays at the end of the
// line it terminates (its width is 0 and rendering skips it).
struct TextLine
{
    std::size_t begin;
    std::size_t end;
    int width;
};

struct TextCursorCell
{
    int row = 0;
    int col = 0;
    std::size_t glyph      = static_cast<std::size_t>(-1);
    bool on_glyph          = false;
    bool extra_row         = false; // cursor needs a row after the last wrapped line
};

// Byte-offset based, CJK-aware text layout shared by the input element and the
// input event handler. The line-breaking rules mirror WrappedText: CJK
// characters may break between any two characters, Latin words break at
// spaces (or are hard-split when wider than a line), closing punctuation does
// not start a line and opening punctuation does not end a line. Unlike
// WrappedText, spaces are kept in the wrapped lines so that cursor and mouse
// positions map back to byte offsets without gaps.
class TextLayout
{
public:
    explicit TextLayout(std::string_view text)
        : m_text_size(text.size())
    {
        buildGlyphs(text);
        buildTokens();
    }

    int naturalWidth() const noexcept
    {
        return m_natural_width;
    }

    const std::vector<TextGlyph> &glyphs() const noexcept
    {
        return m_glyphs;
    }

    std::vector<TextLine> wrap(int max_width) const
    {
        if (max_width < 1)
            max_width = 1;

        std::vector<TextLine> lines;
        if (m_glyphs.empty())
        {
            lines.push_back({0, 0, 0});
            return lines;
        }

        std::size_t line_begin = 0;
        std::size_t line_end   = 0;
        int line_width         = 0;
        bool line_started      = false;
        bool preserve_leading_spaces = true;

        auto appendRange = [&](std::size_t begin, std::size_t end, int width)
        {
            if (!line_started)
            {
                line_begin   = begin;
                line_started = true;
            }
            line_end = end;
            line_width += width;
        };
        auto flush = [&]()
        {
            lines.push_back({line_begin, line_end, line_width});
            line_begin   = line_end;
            line_width   = 0;
            line_started = false;
        };
        auto appendSpacesGreedy = [&](std::size_t begin, std::size_t end)
        {
            for (std::size_t i = begin; i < end; ++i)
            {
                const int width = m_glyphs[i].width;
                if (line_started && line_width + width > max_width)
                {
                    flush();
                    preserve_leading_spaces = false;
                }
                appendRange(i, i + 1, width);
            }
        };

        // Spaces are held back until the next word is known: at a soft wrap
        // they stay at the end of the current line when they fit, and are
        // otherwise dropped so the next line never starts with an indent.
        bool has_pending      = false;
        std::size_t pending_begin = 0;
        std::size_t pending_end   = 0;
        int pending_width     = 0;

        for (const auto &token : m_tokens)
        {
            if (token.kind == TokenKind::space)
            {
                if (!has_pending)
                {
                    pending_begin = token.begin;
                    pending_end   = token.end;
                    pending_width = token.width;
                    has_pending   = true;
                }
                else
                {
                    pending_end = token.end;
                    pending_width += token.width;
                }
                continue;
            }

            if (token.kind == TokenKind::newline)
            {
                if (has_pending)
                {
                    appendSpacesGreedy(pending_begin, pending_end);
                    has_pending = false;
                }
                appendRange(token.begin, token.end, 0);
                flush();
                preserve_leading_spaces = true;
                continue;
            }

            if (token.kind != TokenKind::text)
                continue;

            std::size_t pos    = token.begin;
            bool first_chunk   = true;
            while (pos < token.end)
            {
                const std::size_t chunk_begin = pos;
                int chunk_width               = 0;
                if (token.width <= max_width)
                {
                    chunk_width = token.width;
                    pos         = token.end;
                }
                else
                {
                    // Hard-split a token that cannot fit on a line of its own.
                    while (pos < token.end)
                    {
                        const int width = m_glyphs[pos].width;
                        if (chunk_width > 0 && chunk_width + width > max_width)
                            break;
                        chunk_width += width;
                        ++pos;
                    }
                }
                const std::size_t chunk_end = pos;

                if (first_chunk && has_pending)
                {
                    if (line_started)
                    {
                        if (line_width + pending_width + chunk_width <= max_width)
                        {
                            appendRange(pending_begin, pending_end, pending_width);
                        }
                        else
                        {
                            // Keep the spaces that fit at the end of this line,
                            // then break before the word.
                            for (std::size_t i = pending_begin; i < pending_end; ++i)
                            {
                                const int width = m_glyphs[i].width;
                                if (line_started && line_width + width <= max_width)
                                    appendRange(i, i + 1, width);
                                else
                                    break;
                            }
                            flush();
                            preserve_leading_spaces = false;
                        }
                    }
                    else if (preserve_leading_spaces)
                    {
                        appendSpacesGreedy(pending_begin, pending_end);
                    }
                    has_pending = false;
                }
                first_chunk = false;

                if (line_started && line_width + chunk_width > max_width)
                {
                    flush();
                    preserve_leading_spaces = false;
                }
                appendRange(chunk_begin, chunk_end, chunk_width);
            }
        }

        if (has_pending)
            appendSpacesGreedy(pending_begin, pending_end);

        // Always emit the final line, including an empty line after a trailing
        // newline (or for empty text).
        lines.push_back({line_begin, line_end, line_width});
        return lines;
    }

    // Map a byte offset to the glyph boundary index at `byte_offset`.
    std::size_t glyphBoundary(std::size_t byte_offset) const noexcept
    {
        for (std::size_t i = 0; i < m_glyphs.size(); ++i)
        {
            if (byte_offset <= m_glyphs[i].begin)
                return i;
            if (byte_offset < m_glyphs[i].end)
                return i;
        }
        return m_glyphs.size();
    }

    // Locate the cursor cell for `byte_offset` in the wrapped `lines`.
    TextCursorCell locateCursor(std::size_t byte_offset,
                                const std::vector<TextLine> &lines,
                                int max_width,
                                bool allow_extra_row) const
    {
        if (max_width < 1)
            max_width = 1;

        TextCursorCell cell;
        if (lines.empty())
            return cell;

        const std::size_t glyph = glyphBoundary(byte_offset);
        for (std::size_t i = 0; i < lines.size(); ++i)
        {
            const TextLine &line = lines[i];
            if (glyph >= line.begin && glyph < line.end)
            {
                cell.row = static_cast<int>(i);
                cell.col = widthBetween(line.begin, glyph);
                if (m_glyphs[glyph].kind == TextGlyph::Kind::newline)
                {
                    cell.on_glyph = false;
                }
                else
                {
                    cell.on_glyph = true;
                    cell.glyph    = glyph;
                }
                return finishCursor(cell, lines, max_width, allow_extra_row, byte_offset);
            }

            if (glyph == line.end)
            {
                // The next line owns the boundary when it starts at the same
                // glyph (soft/hard wrap, or an empty trailing line after '\n').
                if (i + 1 < lines.size() && lines[i + 1].begin == glyph)
                    continue;
                cell.row       = static_cast<int>(i);
                cell.col       = line.width;
                cell.on_glyph  = false;
                return finishCursor(cell, lines, max_width, allow_extra_row, byte_offset);
            }

            if (glyph < line.begin)
            {
                // Cursor falls in a gap (dropped spaces at a soft wrap).
                if (i > 0 && lines[i - 1].width < max_width)
                {
                    cell.row      = static_cast<int>(i - 1);
                    cell.col      = lines[i - 1].width;
                    cell.on_glyph = false;
                    return finishCursor(cell, lines, max_width, allow_extra_row, byte_offset);
                }
                cell.row = static_cast<int>(i);
                cell.col = 0;
                if (line.end > line.begin &&
                    m_glyphs[line.begin].kind != TextGlyph::Kind::newline)
                {
                    cell.on_glyph = true;
                    cell.glyph    = line.begin;
                }
                else
                {
                    cell.on_glyph = false;
                    cell.glyph    = static_cast<std::size_t>(-1);
                }
                return cell;
            }
        }

        const std::size_t last = lines.size() - 1;
        cell.row               = static_cast<int>(last);
        cell.col               = lines[last].width;
        cell.on_glyph          = false;
        return finishCursor(cell, lines, max_width, allow_extra_row, byte_offset);
    }

    // Map a click at (row, column) inside the wrapped `lines` back to a byte
    // offset. `row` / `column` are relative to the input's top-left corner.
    std::size_t byteAtColumn(const std::vector<TextLine> &lines, int row, int column) const
    {
        if (lines.empty())
            return 0;
        if (row < 0)
            row = 0;
        if (row >= static_cast<int>(lines.size()))
            row = static_cast<int>(lines.size()) - 1;

        const TextLine &line = lines[static_cast<std::size_t>(row)];
        int x                = 0;
        for (std::size_t i = line.begin; i < line.end; ++i)
        {
            const TextGlyph &glyph = m_glyphs[i];
            if (glyph.kind == TextGlyph::Kind::newline)
                return glyph.begin;
            if (column < x + glyph.width)
            {
                if (glyph.width > 1 && column - x > glyph.width / 2)
                    return glyph.end;
                return glyph.begin;
            }
            x += glyph.width;
        }

        for (std::size_t i = line.end; i > line.begin;)
        {
            --i;
            if (m_glyphs[i].kind != TextGlyph::Kind::newline)
                return m_glyphs[i].end;
        }
        if (line.begin < m_glyphs.size())
            return m_glyphs[line.begin].begin;
        return m_text_size;
    }

private:
    enum class TokenKind
    {
        text,
        space,
        newline,
        open,
        close,
    };

    struct Token
    {
        std::size_t begin;
        std::size_t end;
        int width;
        TokenKind kind;
    };

    static std::size_t nextCodepointEnd(std::string_view text, std::size_t pos) noexcept
    {
        ++pos;
        while (pos < text.size() && (static_cast<unsigned char>(text[pos]) & 0xC0u) == 0x80u)
            ++pos;
        return pos;
    }

    void buildGlyphs(std::string_view text)
    {
        m_glyphs.reserve(text.size());
        for (std::size_t pos = 0; pos < text.size();)
        {
            const std::size_t next = nextCodepointEnd(text, pos);
            const std::string_view g(text.data() + pos, next - pos);

            if (g == "\n")
            {
                m_glyphs.push_back({pos, next, 0, TextGlyph::Kind::newline, std::string(g)});
                pos = next;
                continue;
            }

            const unsigned char first = static_cast<unsigned char>(g[0]);
            const bool ascii_control  = g.size() == 1 && (first < 0x20u || first == 0x7Fu);
            if (!ascii_control)
            {
                const int width = ftxui::string_width(g);
                if (width <= 0)
                {
                    // Combining mark: attach it to the preceding glyph.
                    if (!m_glyphs.empty() && m_glyphs.back().kind != TextGlyph::Kind::newline)
                    {
                        m_glyphs.back().text.append(g);
                        m_glyphs.back().end = next;
                        const int merged    = ftxui::string_width(m_glyphs.back().text);
                        if (merged > m_glyphs.back().width)
                            m_glyphs.back().width = merged;
                    }
                }
                else
                {
                    TextGlyph::Kind kind;
                    if (g == " " || g == "\u3000")
                        kind = TextGlyph::Kind::space;
                    else if (isOpeningPunct(g))
                        kind = TextGlyph::Kind::open;
                    else if (isClosingPunct(g))
                        kind = TextGlyph::Kind::close;
                    else if (width > 1)
                        kind = TextGlyph::Kind::wide;
                    else
                        kind = TextGlyph::Kind::word;
                    m_glyphs.push_back({pos, next, width, kind, std::string(g)});
                }
            }
            pos = next;
        }

        int current_width = 0;
        m_natural_width   = 0;
        for (const auto &glyph : m_glyphs)
        {
            if (glyph.kind == TextGlyph::Kind::newline)
            {
                m_natural_width = std::max(m_natural_width, current_width);
                current_width   = 0;
                continue;
            }
            current_width += glyph.width;
        }
        m_natural_width = std::max(m_natural_width, current_width);
    }

    void buildTokens()
    {
        std::vector<Token> raw;
        raw.reserve(m_glyphs.size());
        for (std::size_t i = 0; i < m_glyphs.size();)
        {
            const TextGlyph &glyph = m_glyphs[i];
            switch (glyph.kind)
            {
            case TextGlyph::Kind::newline:
                raw.push_back({i, i + 1, 0, TokenKind::newline});
                ++i;
                break;

            case TextGlyph::Kind::space:
            {
                Token token{i, i, 0, TokenKind::space};
                while (i < m_glyphs.size() && m_glyphs[i].kind == TextGlyph::Kind::space)
                {
                    token.end = i + 1;
                    token.width += m_glyphs[i].width;
                    ++i;
                }
                raw.push_back(token);
                break;
            }

            case TextGlyph::Kind::word:
            {
                Token token{i, i, 0, TokenKind::text};
                while (i < m_glyphs.size() && m_glyphs[i].kind == TextGlyph::Kind::word)
                {
                    token.end = i + 1;
                    token.width += m_glyphs[i].width;
                    ++i;
                }
                raw.push_back(token);
                break;
            }

            case TextGlyph::Kind::wide:
                raw.push_back({i, i + 1, glyph.width, TokenKind::text});
                ++i;
                break;

            case TextGlyph::Kind::open:
                raw.push_back({i, i + 1, glyph.width, TokenKind::open});
                ++i;
                break;

            case TextGlyph::Kind::close:
                raw.push_back({i, i + 1, glyph.width, TokenKind::close});
                ++i;
                break;
            }
        }

        // Glue closing punctuation to the preceding token so it never starts
        // a line.
        std::vector<Token> merged;
        merged.reserve(raw.size());
        for (const Token &token : raw)
        {
            if (token.kind == TokenKind::close && !merged.empty() &&
                (merged.back().kind == TokenKind::text || merged.back().kind == TokenKind::close))
            {
                merged.back().end = token.end;
                merged.back().width += token.width;
                continue;
            }
            merged.push_back(token);
        }

        // Glue opening punctuation to the following token so it never ends a
        // line.
        m_tokens.clear();
        m_tokens.reserve(merged.size());
        for (std::size_t i = merged.size(); i-- > 0;)
        {
            Token token = merged[i];
            if (token.kind == TokenKind::open)
            {
                if (!m_tokens.empty() && m_tokens.back().kind == TokenKind::text)
                {
                    m_tokens.back().begin = token.begin;
                    m_tokens.back().width += token.width;
                    continue;
                }
                token.kind = TokenKind::text;
                m_tokens.push_back(token);
                continue;
            }
            if (token.kind == TokenKind::close)
                token.kind = TokenKind::text;
            m_tokens.push_back(token);
        }
        std::reverse(m_tokens.begin(), m_tokens.end());
    }

    int widthBetween(std::size_t begin, std::size_t end) const noexcept
    {
        int width = 0;
        if (end > m_glyphs.size())
            end = m_glyphs.size();
        for (std::size_t i = begin; i < end; ++i)
            width += m_glyphs[i].width;
        return width;
    }

    TextCursorCell finishCursor(TextCursorCell cell,
                                const std::vector<TextLine> &lines,
                                int max_width,
                                bool allow_extra_row,
                                std::size_t byte_offset) const
    {
        if (cell.on_glyph || cell.col < max_width)
            return cell;

        const int next_row = cell.row + 1;
        if (next_row < static_cast<int>(lines.size()))
        {
            cell.row = next_row;
            cell.col = 0;
            const TextLine &next = lines[static_cast<std::size_t>(next_row)];
            if (next.end > next.begin &&
                m_glyphs[next.begin].kind != TextGlyph::Kind::newline)
            {
                cell.on_glyph = true;
                cell.glyph    = next.begin;
            }
            else
            {
                cell.on_glyph = false;
                cell.glyph    = static_cast<std::size_t>(-1);
            }
            return cell;
        }

        if (allow_extra_row && byte_offset >= m_text_size)
        {
            cell.row       = static_cast<int>(lines.size());
            cell.col       = 0;
            cell.on_glyph  = false;
            cell.extra_row = true;
        }
        return cell;
    }

    std::vector<TextGlyph> m_glyphs;
    std::vector<Token> m_tokens;
    int m_natural_width = 0;
    std::size_t m_text_size = 0;
};

} // namespace exftxui::detail
