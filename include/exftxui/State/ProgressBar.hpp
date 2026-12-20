#pragma once

namespace exftxui
{

// Explicit state of a progress bar. Progress is a ratio in [0, 1].
class ProgressBarState
{
public:
    ProgressBarState() = default;

    explicit ProgressBarState(double progress) noexcept
    {
        setProgress(progress);
    }

    double getProgress() const noexcept
    {
        return m_progress;
    }

    void setProgress(double progress) noexcept
    {
        if (progress < 0.0)
            progress = 0.0;
        if (progress > 1.0)
            progress = 1.0;
        m_progress = progress;
    }

    void advance(double delta) noexcept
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
    double m_progress{0.0};
};

} // namespace exftxui
