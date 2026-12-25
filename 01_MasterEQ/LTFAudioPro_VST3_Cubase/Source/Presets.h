#pragma once
#include <array>

namespace ltf
{
struct BandPreset
{
    float freqHz;
    float gainDb;
    float q;
    int type; // 0=Bell, 1=LowShelf, 2=HighShelf, 3=Notch, 4=LowCut, 5=HighCut
    bool dynamicLink;
};

struct EqPreset
{
    const char* id;
    const char* category;
    const char* name;
    float lowCutFreq;
    bool lowCutEnabled;
    float highCutFreq;
    bool highCutEnabled;
    float tilt;
    float dynamicEq;
    float outputGain;
    float sensitivity;
    std::array<BandPreset, 8> bands;
};

inline constexpr std::array<EqPreset, 20> kFactoryPresets { {
    { "gtr-clean", "guitars", "GTR - Clean Glass", 85.0f, true, 16500.0f, false, 0.90f, 42.0f, 0.00f, 58.0f,
                {{
            { 85.0f, -2.00f, 1.10f, 0, true },
            { 185.0f, 1.80f, 1.20f, 0, true },
            { 390.0f, -2.80f, 2.20f, 0, true },
            { 880.0f, 0.50f, 1.60f, 0, true },
            { 2400.0f, 2.40f, 1.40f, 0, true },
            { 4800.0f, 1.20f, 2.00f, 0, true },
            { 8200.0f, 2.60f, 1.20f, 0, true },
            { 12500.0f, 1.80f, 0.80f, 2, true }
                }}
    },
    { "gtr-drive", "guitars", "GTR - Overdrive Warm", 95.0f, true, 11500.0f, true, 0.20f, 50.0f, 0.00f, 62.0f,
        {{
            { 95.0f, -1.50f, 1.00f, 0, true },
            { 210.0f, 2.60f, 1.30f, 0, true },
            { 450.0f, -3.10f, 2.40f, 0, true },
            { 920.0f, 1.80f, 1.80f, 0, true },
            { 1800.0f, 3.10f, 1.50f, 0, true },
            { 3200.0f, 0.90f, 2.10f, 0, true },
            { 5200.0f, -2.20f, 3.20f, 0, true },
            { 9800.0f, 1.40f, 0.90f, 2, true }
                }}
    },
    { "gtr-crunch", "guitars", "GTR - British Crunch", 105.0f, true, 10800.0f, true, 0.40f, 55.0f, 0.50f, 64.0f,
        {{
            { 110.0f, -2.20f, 1.20f, 0, true },
            { 195.0f, 2.20f, 1.40f, 0, true },
            { 410.0f, -2.60f, 2.00f, 0, true },
            { 760.0f, 0.80f, 1.50f, 0, true },
            { 1450.0f, 3.80f, 1.60f, 0, true },
            { 2800.0f, 1.60f, 1.90f, 0, true },
            { 4400.0f, -2.90f, 3.60f, 0, true },
            { 8800.0f, 1.20f, 0.90f, 2, true }
        }}
    },
    { "gtr-distortion", "guitars", "GTR - Modern High-Gain", 112.0f, true, 9800.0f, true, -0.20f, 66.0f, 0.00f, 72.0f,
        {{
            { 115.0f, 2.80f, 1.50f, 0, true },
            { 240.0f, -1.80f, 1.80f, 0, true },
            { 420.0f, -4.20f, 2.60f, 0, true },
            { 950.0f, 0.40f, 1.60f, 0, true },
            { 1750.0f, 3.50f, 1.70f, 0, true },
            { 3400.0f, -1.60f, 2.80f, 0, true },
            { 4250.0f, -4.80f, 4.50f, 0, true },
            { 9200.0f, 2.00f, 0.85f, 2, true }
        }}
    },
    { "gtr-fuzz", "guitars", "GTR - Fuzz Heavy", 56.0f, true, 18500.0f, false, 0.80f, 62.0f, 0.00f, 68.0f,
        {{
            { 72.0f, 1.40f, 1.10f, 0, true },
            { 178.0f, 5.20f, 1.15f, 0, true },
            { 395.0f, -3.80f, 1.85f, 0, true },
            { 680.0f, 0.40f, 1.60f, 0, true },
            { 1420.0f, 4.60f, 1.35f, 0, true },
            { 2550.0f, 1.80f, 1.70f, 0, true },
            { 4100.0f, -4.40f, 2.20f, 0, true },
            { 9800.0f, 3.60f, 0.72f, 2, true }
        }}
    },
    { "bass-finger", "bass", "BASS - Finger Groove", 34.0f, true, 7200.0f, true, -1.10f, 54.0f, 0.50f, 70.0f,
        {{
            { 52.0f, -1.60f, 1.40f, 0, true },
            { 92.0f, 3.40f, 1.30f, 0, true },
            { 240.0f, -2.80f, 2.00f, 0, true },
            { 480.0f, -1.20f, 1.70f, 0, true },
            { 860.0f, 2.80f, 1.60f, 0, true },
            { 1850.0f, 1.40f, 1.80f, 0, true },
            { 3800.0f, -2.00f, 2.00f, 0, true },
            { 6400.0f, -3.20f, 0.90f, 2, true }
        }}
    },
    { "bass-pick", "bass", "BASS - Pick Punch", 38.0f, true, 9500.0f, true, -0.60f, 60.0f, 0.00f, 74.0f,
        {{
            { 60.0f, 2.20f, 1.60f, 0, true },
            { 120.0f, 1.60f, 1.40f, 0, true },
            { 290.0f, -3.60f, 2.20f, 0, true },
            { 640.0f, 1.10f, 1.50f, 0, true },
            { 1900.0f, 3.40f, 1.70f, 0, true },
            { 3100.0f, 1.80f, 2.20f, 0, true },
            { 5200.0f, -1.80f, 2.50f, 0, true },
            { 8600.0f, -2.40f, 0.80f, 2, true }
        }}
    },
    { "bass-sub", "bass", "BASS - Sub Monolith", 26.0f, true, 3800.0f, true, -2.20f, 48.0f, 0.00f, 65.0f,
        {{
            { 44.0f, 3.80f, 1.20f, 0, true },
            { 88.0f, 2.10f, 1.60f, 0, true },
            { 170.0f, -2.40f, 2.00f, 0, true },
            { 350.0f, -3.00f, 1.80f, 0, true },
            { 720.0f, 0.80f, 1.50f, 0, true },
            { 1400.0f, -1.20f, 1.40f, 0, true },
            { 2800.0f, -2.80f, 1.30f, 0, true },
            { 5400.0f, -4.50f, 0.80f, 2, true }
        }}
    },
    { "drm-kick", "drums", "DRM - Kick Tight Punch", 28.0f, true, 14000.0f, false, -0.40f, 58.0f, 0.80f, 76.0f,
        {{
            { 62.0f, 4.80f, 1.30f, 0, true },
            { 140.0f, -1.80f, 2.00f, 0, true },
            { 310.0f, -6.20f, 1.90f, 0, true },
            { 780.0f, -2.40f, 1.60f, 0, true },
            { 2200.0f, 1.20f, 1.80f, 0, true },
            { 3800.0f, 4.20f, 1.90f, 0, true },
            { 7200.0f, 1.50f, 1.40f, 0, true },
            { 12000.0f, -1.00f, 0.80f, 2, true }
        }}
    },
    { "drm-snare", "drums", "DRM - Snare Crack", 78.0f, true, 16800.0f, false, 0.70f, 64.0f, 0.50f, 70.0f,
        {{
            { 110.0f, -2.00f, 1.40f, 0, true },
            { 195.0f, 3.80f, 1.70f, 0, true },
            { 560.0f, -3.50f, 2.80f, 0, true },
            { 980.0f, -1.60f, 2.20f, 0, true },
            { 2400.0f, 2.60f, 1.50f, 0, true },
            { 4900.0f, 3.40f, 1.60f, 0, true },
            { 8600.0f, 2.20f, 1.20f, 0, true },
            { 13500.0f, 2.00f, 0.80f, 2, true }
        }}
    },
    { "drm-hihat", "drums", "DRM - Hi-Hat Silky Air", 340.0f, true, 19500.0f, false, 2.10f, 52.0f, -0.50f, 60.0f,
        {{
            { 380.0f, -4.20f, 1.20f, 1, true },
            { 760.0f, -2.40f, 1.50f, 0, true },
            { 1400.0f, -1.00f, 1.60f, 0, true },
            { 2900.0f, -1.80f, 2.20f, 0, true },
            { 5200.0f, -3.10f, 3.80f, 0, true },
            { 8200.0f, 1.80f, 1.50f, 0, true },
            { 11800.0f, 3.20f, 1.20f, 0, true },
            { 15800.0f, 2.60f, 0.75f, 2, true }
        }}
    },
    { "drm-toms", "drums", "DRM - Toms Resonance", 52.0f, true, 12800.0f, true, -0.30f, 56.0f, 0.00f, 66.0f,
        {{
            { 88.0f, 3.60f, 1.50f, 0, true },
            { 165.0f, 2.10f, 1.60f, 0, true },
            { 440.0f, -5.40f, 1.90f, 0, true },
            { 820.0f, -2.20f, 2.00f, 0, true },
            { 2100.0f, 1.80f, 1.80f, 0, true },
            { 4600.0f, 3.60f, 1.50f, 0, true },
            { 7800.0f, 1.20f, 1.40f, 0, true },
            { 11500.0f, -1.20f, 0.80f, 2, true }
        }}
    },
    { "str-ensemble", "strings", "STR - Cinematic Silk", 92.0f, true, 19200.0f, false, 0.90f, 38.0f, 0.00f, 54.0f,
        {{
            { 140.0f, 1.20f, 1.20f, 0, true },
            { 340.0f, -2.40f, 1.60f, 0, true },
            { 620.0f, -1.10f, 1.80f, 0, true },
            { 1350.0f, 0.80f, 1.40f, 0, true },
            { 2600.0f, -1.50f, 2.10f, 0, true },
            { 4800.0f, 1.40f, 1.60f, 0, true },
            { 8900.0f, 2.60f, 1.20f, 0, true },
            { 14000.0f, 3.10f, 0.75f, 2, true }
        }}
    },
    { "str-cello", "strings", "STR - Cello Warmth", 64.0f, true, 11200.0f, true, -0.70f, 40.0f, 0.00f, 56.0f,
        {{
            { 98.0f, 1.80f, 1.40f, 0, true },
            { 185.0f, 2.90f, 1.30f, 0, true },
            { 380.0f, -2.20f, 2.00f, 0, true },
            { 720.0f, 0.90f, 1.60f, 0, true },
            { 1650.0f, -1.10f, 1.80f, 0, true },
            { 3200.0f, 1.40f, 1.50f, 0, true },
            { 6200.0f, -0.80f, 1.30f, 0, true },
            { 10200.0f, -1.80f, 0.85f, 2, true }
        }}
    },
    { "pad-analog", "pads", "PAD - Analog Cloud", 118.0f, true, 17500.0f, false, 0.50f, 46.0f, -0.50f, 62.0f,
        {{
            { 160.0f, -1.40f, 1.20f, 0, true },
            { 320.0f, -3.10f, 1.70f, 0, true },
            { 680.0f, -1.80f, 1.60f, 0, true },
            { 1500.0f, -2.20f, 1.90f, 0, true },
            { 3100.0f, -1.40f, 2.00f, 0, true },
            { 5800.0f, 1.60f, 1.50f, 0, true },
            { 9400.0f, 2.80f, 1.10f, 0, true },
            { 14500.0f, 3.40f, 0.72f, 2, true }
        }}
    },
    { "syn-lead", "synth", "SYN - Lead Saw Cut", 140.0f, true, 16000.0f, false, 1.10f, 55.0f, 0.00f, 65.0f,
        {{
            { 180.0f, -2.50f, 1.30f, 0, true },
            { 390.0f, -2.80f, 2.00f, 0, true },
            { 880.0f, 1.20f, 1.60f, 0, true },
            { 1650.0f, 3.20f, 1.50f, 0, true },
            { 3100.0f, 2.80f, 1.60f, 0, true },
            { 5400.0f, -1.40f, 3.00f, 0, true },
            { 8800.0f, 2.20f, 1.20f, 0, true },
            { 13200.0f, 2.40f, 0.80f, 2, true }
        }}
    },
    { "syn-pluck", "synth", "SYN - Transient Pluck", 130.0f, true, 15500.0f, false, 0.80f, 48.0f, 0.00f, 60.0f,
        {{
            { 165.0f, -1.80f, 1.40f, 0, true },
            { 340.0f, -2.00f, 1.80f, 0, true },
            { 720.0f, 0.60f, 1.50f, 0, true },
            { 1950.0f, 2.80f, 1.80f, 0, true },
            { 3600.0f, 2.10f, 1.70f, 0, true },
            { 6200.0f, 0.80f, 1.90f, 0, true },
            { 9800.0f, 2.40f, 1.20f, 0, true },
            { 14000.0f, 1.60f, 0.80f, 2, true }
        }}
    },
    { "amb-air", "ambient", "AMB - Stereo Air Bed", 210.0f, true, 19800.0f, false, 1.80f, 32.0f, -1.00f, 50.0f,
        {{
            { 240.0f, -3.20f, 1.10f, 0, true },
            { 480.0f, -2.60f, 1.50f, 0, true },
            { 920.0f, -1.50f, 1.60f, 0, true },
            { 1850.0f, -1.80f, 1.80f, 0, true },
            { 3400.0f, 0.90f, 1.50f, 0, true },
            { 6800.0f, 2.60f, 1.20f, 0, true },
            { 10800.0f, 3.40f, 1.10f, 0, true },
            { 15500.0f, 4.00f, 0.72f, 2, true }
        }}
    },
    { "vox-lead", "vocals", "VOX - Modern Lead Silk", 96.0f, true, 19500.0f, false, 1.00f, 70.0f, 0.50f, 72.0f,
        {{
            { 120.0f, 1.20f, 1.50f, 0, true },
            { 290.0f, -3.20f, 2.10f, 0, true },
            { 520.0f, -1.80f, 2.40f, 0, true },
            { 1150.0f, 0.90f, 1.50f, 0, true },
            { 2800.0f, 3.20f, 1.40f, 0, true },
            { 4400.0f, 1.80f, 1.60f, 0, true },
            { 6800.0f, -2.80f, 4.20f, 0, true },
            { 12500.0f, 3.80f, 0.75f, 2, true }
        }}
    },
    { "vox-backing", "vocals", "VOX - Backing Tuck", 185.0f, true, 14500.0f, true, 0.40f, 60.0f, -1.50f, 68.0f,
        {{
            { 220.0f, -2.80f, 1.40f, 0, true },
            { 460.0f, -2.20f, 1.80f, 0, true },
            { 980.0f, -1.00f, 1.70f, 0, true },
            { 2200.0f, -2.80f, 1.60f, 0, true },
            { 3800.0f, -1.80f, 2.00f, 0, true },
            { 6500.0f, -2.20f, 3.20f, 0, true },
            { 9800.0f, 2.10f, 1.10f, 0, true },
            { 13200.0f, 2.40f, 0.80f, 2, true }
        }}
    }
} };
} // namespace ltf
