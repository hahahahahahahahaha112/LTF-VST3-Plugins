#pragma once
#include <algorithm>
#include <cmath>
#include <array>

namespace ltf
{
struct AntiClashStatus
{
    float subEnergy = 0.0f;
    float lowMidClash = 0.0f;
    float presenceClash = 0.0f;
    float airEnergy = 0.0f;
};

inline float clampSafe(float v, float lo, float hi) noexcept
{
    if (!std::isfinite(v)) return lo;
    return std::max(lo, std::min(hi, v));
}

inline AntiClashStatus estimateMaskingFromBands(
    const std::array<float, 8>& bandDb,
    float sensitivity01,
    bool autoCarve) noexcept
{
    AntiClashStatus s;
    const float relief = autoCarve ? 0.58f : 1.0f;
    s.subEnergy     = clampSafe((0.45f + bandDb[0] * 0.04f) * sensitivity01, 0.0f, 1.0f);
    s.lowMidClash   = clampSafe((0.78f + bandDb[2] * 0.06f) * sensitivity01 * relief, 0.0f, 1.0f);
    s.presenceClash = clampSafe((0.82f + bandDb[5] * 0.06f) * sensitivity01 * relief, 0.0f, 1.0f);
    s.airEnergy     = clampSafe((0.36f + bandDb[7] * 0.04f) * sensitivity01, 0.0f, 1.0f);
    return s;
}
} // namespace ltf
