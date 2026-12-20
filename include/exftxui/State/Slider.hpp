#pragma once

#include <algorithm>
#include <cmath>
#include <ftxui/screen/box.hpp>
#include <utility>

namespace exftxui
{

// Explicit state of a numeric slider. Values are clamped to [min, max] and
// moved in `step` increments.
class SliderState
{
public:
    SliderState() = default;

    SliderState(double value, double min, double max, double step = 1.0)
        : m_step(step > 0.0 && !std::isnan(step) ? step : 1.0)
    {
        setRange(min, max);
        setValue(value);
    }

    double getValue() const noexcept
    {
        return m_value;
    }

    void setValue(double value) noexcept
    {
        if (std::isnan(value))
            return;
        m_value = std::clamp(value, m_min, m_max);
    }

    double getMin() const noexcept
    {
        return m_min;
    }

    double getMax() const noexcept
    {
        return m_max;
    }

    void setRange(double min, double max) noexcept
    {
        if (std::isnan(min) || std::isnan(max))
            return;
        if (max < min)
            std::swap(min, max);
        m_min = min;
        m_max = max;
        setValue(m_value);
    }

    double getStep() const noexcept
    {
        return m_step;
    }

    void setStep(double step) noexcept
    {
        if (step > 0.0 && !std::isnan(step))
            m_step = step;
    }

    void increment() noexcept
    {
        setValue(m_value + m_step);
    }

    void decrement() noexcept
    {
        setValue(m_value - m_step);
    }

    // Set the value from a 0..1 position along the track, snapped to `step`.
    void setValueFromRatio(double ratio) noexcept
    {
        if (std::isnan(ratio))
            return;
        if (m_max <= m_min)
        {
            setValue(m_min);
            return;
        }
        ratio = std::clamp(ratio, 0.0, 1.0);
        double value = m_min + ratio * (m_max - m_min);
        if (m_step > 0.0)
        {
            const double steps = std::round((value - m_min) / m_step);
            value = m_min + steps * m_step;
        }
        setValue(value);
    }

    float getRatio() const noexcept
    {
        if (m_max <= m_min)
            return 0.0f;
        return static_cast<float>((m_value - m_min) / (m_max - m_min));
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

    bool isDragging() const noexcept
    {
        return m_dragging;
    }

    void setDragging(bool dragging) noexcept
    {
        m_dragging = dragging;
    }

    // Geometry of the slider track, updated by renderSlider().
    ftxui::Box &box() const noexcept
    {
        return m_box;
    }

    const ftxui::Box &getBox() const noexcept
    {
        return m_box;
    }

private:
    double m_value{0.0};
    double m_min{0.0};
    double m_max{100.0};
    double m_step{1.0};
    bool m_focused{};
    bool m_dragging{};
    mutable ftxui::Box m_box{1, 0, 1, 0};
};

} // namespace exftxui
