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

    SliderState(float value, float min, float max, float step = 1.0f)
        : m_step(step)
    {
        setRange(min, max);
        setValue(value);
    }

    float getValue() const noexcept
    {
        return m_value;
    }

    void setValue(float value) noexcept
    {
        m_value = std::clamp(value, m_min, m_max);
    }

    float getMin() const noexcept
    {
        return m_min;
    }

    float getMax() const noexcept
    {
        return m_max;
    }

    void setRange(float min, float max) noexcept
    {
        if (max < min)
            std::swap(min, max);
        m_min = min;
        m_max = max;
        setValue(m_value);
    }

    float getStep() const noexcept
    {
        return m_step;
    }

    void setStep(float step) noexcept
    {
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
    void setValueFromRatio(float ratio) noexcept
    {
        ratio       = std::clamp(ratio, 0.0f, 1.0f);
        float value = m_min + ratio * (m_max - m_min);
        if (m_step > 0.0f)
        {
            const float steps = std::round((value - m_min) / m_step);
            value             = m_min + steps * m_step;
        }
        setValue(value);
    }

    float getRatio() const noexcept
    {
        return (m_value - m_min) / (m_max - m_min);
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
    float m_value{0.0f};
    float m_min{0.0f};
    float m_max{100.0f};
    float m_step{1.0f};
    bool m_focused{};
    bool m_dragging{};
    mutable ftxui::Box m_box{1, 0, 1, 0};
};

} // namespace exftxui
