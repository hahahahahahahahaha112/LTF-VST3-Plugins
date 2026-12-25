#pragma once
#include <array>

namespace MixBridgePresets
{
    struct GenreTarget
    {
        const char* name;
        float targetLufs;
        float ceilingDb;
        float lowShelfDb;
        float lowMidDb;
        float presenceDb;
        float airShelfDb;
        float compRatio;
        float compAttackMs;
        float compReleaseMs;
        float widthPercent;
        float monoBelowHz;
    };

    // Snapshot default dari aplikasi web MixBridge (pop / master)
    constexpr float kDefaultInputTrimDb   = 0.00f;
    constexpr float kDefaultHpfHz         = 30.0f;
    constexpr float kDefaultLowFreqHz     = 110.0f;
    constexpr float kDefaultLowGainDb     = 0.00f;
    constexpr float kDefaultLowMidFreqHz  = 360.0f;
    constexpr float kDefaultLowMidGainDb  = 0.00f;
    constexpr float kDefaultMidFreqHz     = 1200.0f;
    constexpr float kDefaultMidGainDb     = 0.00f;
    constexpr float kDefaultPresFreqHz    = 3800.0f;
    constexpr float kDefaultPresGainDb    = 0.00f;
    constexpr float kDefaultAirFreqHz     = 11000.0f;
    constexpr float kDefaultAirGainDb     = 0.00f;
    constexpr float kDefaultCompThreshDb  = -14.00f;
    constexpr float kDefaultCompRatio     = 2.20f;
    constexpr float kDefaultCompAttackMs  = 18.0f;
    constexpr float kDefaultCompReleaseMs = 120.0f;
    constexpr float kDefaultCompMakeupDb  = 0.00f;
    constexpr float kDefaultWidthPercent  = 100.0f;
    constexpr float kDefaultMonoBelowHz   = 110.0f;
    constexpr float kDefaultLimiterDrive  = 0.00f;
    constexpr float kDefaultLimiterCeil   = -1.00f;

    inline constexpr std::array<GenreTarget, 7> kGenres = {{
    { "Pop / Radio", -11.0f, -1.0f, 1.0f, -0.2f, 0.8f, 0.5f, 2.5f, 14.0f, 110.0f, 112.0f, 110.0f },
    { "Rock / Metal", -10.0f, -1.0f, 0.7f, 0.3f, 1.1f, -0.1f, 3.5f, 18.0f, 95.0f, 108.0f, 120.0f },
    { "EDM / Club", -8.5f, -0.8f, 1.9f, -0.7f, 1.0f, 1.2f, 4.0f, 10.0f, 80.0f, 128.0f, 140.0f },
    { "Akustik / Balada", -14.0f, -1.2f, -0.4f, 0.5f, 0.4f, 0.7f, 1.8f, 28.0f, 180.0f, 104.0f, 90.0f },
    { "Hip-Hop / R&B", -10.5f, -1.0f, 2.1f, -0.6f, 0.9f, 0.8f, 3.0f, 12.0f, 95.0f, 118.0f, 135.0f },
    { "Podcast / Vokal", -16.0f, -1.5f, -2.7f, -0.6f, 1.3f, 0.5f, 3.2f, 8.0f, 120.0f, 60.0f, 150.0f },
    { "Master Streaming", -14.0f, -1.0f, 0.9f, -0.2f, 0.7f, 0.5f, 2.2f, 18.0f, 130.0f, 110.0f, 105.0f },
    }};
}
