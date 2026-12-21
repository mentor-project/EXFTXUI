#pragma once

namespace exftxui
{

// Explicit state of a progress bar. Progress is a ratio in [0, 1].
class ProgressBarState
{
public:
    ProgressBarState() = default;

    explicit ProgressBarState(float progress) noexcept
    {
        setProgress(progress);
    }

    float getProgress() const noexcept
    {
        return m_progress;
    }

    void setProgress(float progress) noexcept
    {
        m_progress = progress;
    }

    void advance(float delta) noexcept
    {
        setProgress(m_progress + delta);
    }

    void reset() noexcept
    {
        m_progress = 0.0;
    }

    void complete() noexcept
    {
        m_progress = 1.0;
    }

private:
    float m_progress{0.0};
};

} // namespace exftxui
