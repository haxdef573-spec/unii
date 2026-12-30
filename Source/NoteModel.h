#pragma once
#include <JuceHeader.h>
#include <vector>

namespace unimpe
{
enum class ExpressionType { pitch, pressure, timbre };

struct CurvePoint
{
    double beat = 0.0;      // Relative to note start
    float value = 0.5f;     // Normalized 0..1
};

struct ExpressionCurve
{
    std::vector<CurvePoint> points;

    float valueAt(double beat) const
    {
        if (points.empty()) return 0.5f;
        if (beat <= points.front().beat) return points.front().value;
        if (beat >= points.back().beat) return points.back().value;

        for (size_t i = 1; i < points.size(); ++i)
        {
            const auto& b = points[i];
            const auto& a = points[i - 1];
            if (beat <= b.beat)
            {
                const auto span = juce::jmax(0.000001, b.beat - a.beat);
                const auto t = static_cast<float>((beat - a.beat) / span);
                return juce::jlimit(0.0f, 1.0f, a.value + (b.value - a.value) * t);
            }
        }
        return points.back().value;
    }
};

struct NoteData
{
    int id = 0;
    int pitch = 60;
    int channel = 2; // MPE lower-zone member channel; channel 1 is master
    double startBeat = 0.0;
    double lengthBeats = 1.0;
    float velocity = 0.8f;
    ExpressionCurve pitchCurve;
    ExpressionCurve pressureCurve;
    ExpressionCurve timbreCurve;
};
}
