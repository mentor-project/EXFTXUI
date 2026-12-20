#pragma once

#include <ftxui/dom/node.hpp>
#include <ftxui/dom/selection.hpp>
#include <ftxui/screen/box.hpp>
#include <ftxui/screen/screen.hpp>

namespace exftxui
{

// A text element that wraps its content to the width of the box assigned to
// it. Unlike ftxui::text(), which splits lines only on '\n', this element
// handles CJK text (fullwidth characters) as well as mixed CJK/Latin text:
//   - CJK characters can be broken between any two characters;
//   - Latin words are kept together and break at spaces (or are hard-split
//     when a single word is wider than the box);
//   - closing punctuation does not start a line and opening punctuation does
//     not end a line;
//   - spaces at a soft line break are dropped.
class WrappedText : public ftxui::Node
{
public:
    explicit WrappedText(std::string_view);

    void Check(ftxui::Node::Status *) override;

    void ComputeRequirement() override;

    void SetBox(ftxui::Box) override;

    void Select(ftxui::Selection &) override;

    void Render(ftxui::Screen &) override;

private:
    enum class ClusterKind
    {
        newline,
        space,
        word,
        wide,
        open,
        close
    };

    struct Cluster
    {
        std::size_t begin;
        std::size_t end;
        int width;
        ClusterKind kind;
    };

    enum class TokenKind
    {
        text,
        space,
        newline,
        open,
        close
    };

    struct Token
    {
        std::size_t begin;
        std::size_t end;
        int width;
        TokenKind kind;
    };

    struct Line
    {
        std::size_t begin;
        std::size_t end;
    };

    // Split the glyphs into clusters and merge them into breakable tokens.
    // ftxui::Utf8ToGlyphs() emits one entry per cell, so a fullwidth character
    // becomes two entries (the character and an empty continuation). Clusters
    // keep those two entries together, while tokens group clusters that must
    // stay on the same line (a Latin word, a character with its trailing
    // punctuation, an opening punctuation with the following character, ...).
    void buildTokens() noexcept;

    void ensureWrapped(int);

    std::vector<Line> wrap(int max_width) const;

    std::vector<std::string> m_glyphs;
    std::vector<Token> m_tokens;
    std::vector<Line> m_lines;
    std::vector<std::pair<int, int>> selection_rows_;
    int m_natural_width               = 0;
    int m_asked_width                 = 1;
    int m_required_lines              = 1;
    int m_wrapped_width               = -1;
    bool m_need_iteration             = true;
    std::size_t selection_first_line_ = 0;
};

inline ftxui::Element wrappedtext(std::string_view text)
{
    return std::make_shared<WrappedText>(text);
}

} // namespace exftxui
