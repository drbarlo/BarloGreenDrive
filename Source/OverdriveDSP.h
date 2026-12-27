#pragma once

#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Green Drive - Dual Circuit Algorithmic Overdrive + 666 Hz Split Shelf
 *
 * Circuit 1: Classic TS-808 (Non-Inverting Op-Amp Feedback Soft Clipper)
 *   - Exact Shockley anti-parallel silicon diode solver (1S1588 / 1N914) in the
 *     op-amp feedback loop: v_d + 2*Rf*Is*sinh(v_d / Vth) = (Rf/Rg) * HPF_720Hz(v_in).
 *   - Preserves the authentic clean dry blend (v_out = v_in + v_d) for pick attack & punch.
 *   - Authentic post-clipping active Tone circuit.
 *
 * Circuit 2: Classic Nobels ODR-1 (Wide-Band Gain + Buffered Hard-Clipper + Spectrum)
 *   - Wide low-mid bandwidth gain stage (~130 Hz knee) into anti-parallel 1N4148
 *     silicon diodes to ground via 10k series resistance.
 *   - Authentic single-knob Nobels Spectrum contour pivoting around ~800 Hz.
 *
 * Pre-Clipping BASS CUT Mod:
 *   - OFF: Authentic vintage low-end for both circuits.
 *   - ON:  ODR-1 BC-style ~220 Hz pre-clipping cut (tightens humbuckers into Marshall);
 *          in 808 mode tightens sub-140 Hz on the clean-blend path.
 *
 * Post-Clipping 666 Hz Split Butterworth Shelf (<666 Hz & >666 Hz):
 *   - Complementary 2nd-order Cytomic TPT SVF Butterworth shelves (Q = 1/sqrt(2)) in
 *     double precision, placed post-clipping / post-Tone (like the active EQ stage in a
 *     Way Huge Green Rhino) so overdrive feel stays intact while voicing is sculpted cleanly.
 *   - At 0 dB both shelves are mathematically exact unity (zero coloration, zero phase shift).
 */
class TptOnePole
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (fc, fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class TptFirstOrderShelf
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (fc / sqG, fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        const float hp = x - lp;
        return lp + G * hp;
    }

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (fc * sqG, fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        const float hp = x - lp;
        return G * lp + hp;
    }

private:
    float z = 0.0f;
};

class TptButterworthShelf64
{
public:
    void prepare (double sampleRate, double centerFreqHz) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        const double clampedFc = std::min (centerFreqHz, clampedFs * 0.45);
        g0 = std::tan (kPi * clampedFc / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        ic1 = 0.0;
        ic2 = 0.0;
    }

    inline float processLowShelf (float xIn, float gainDb) noexcept
    {
        constexpr double k = 1.4142135623730950488; // 1 / Q_butterworth = sqrt(2)
        const double x = static_cast<double> (xIn);
        const double A = std::pow (10.0, static_cast<double> (gainDb) * 0.025);
        const double g = g0 / std::sqrt (A);
        const double a1 = 1.0 / (1.0 + g * (g + k));
        const double a2 = g * a1;
        const double a3 = g * a2;

        const double m0 = 1.0;
        const double m1 = k * (A - 1.0);
        const double m2 = A * A - 1.0;

        const double v3 = x - ic2;
        const double v1 = a1 * ic1 + a2 * v3;
        const double v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0 * v1 - ic1;
        ic2 = 2.0 * v2 - ic2;

        return static_cast<float> (m0 * x + m1 * v1 + m2 * v2);
    }

    inline float processHighShelf (float xIn, float gainDb) noexcept
    {
        constexpr double k = 1.4142135623730950488;
        const double x = static_cast<double> (xIn);
        const double A = std::pow (10.0, static_cast<double> (gainDb) * 0.025);
        const double g = g0 * std::sqrt (A);
        const double a1 = 1.0 / (1.0 + g * (g + k));
        const double a2 = g * a1;
        const double a3 = g * a2;

        const double m0 = A * A;
        const double m1 = k * (1.0 - A) * A;
        const double m2 = 1.0 - A * A;

        const double v3 = x - ic2;
        const double v1 = a1 * ic1 + a2 * v3;
        const double v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0 * v1 - ic1;
        ic2 = 2.0 * v2 - ic2;

        return static_cast<float> (m0 * x + m1 * v1 + m2 * v2);
    }

private:
    double g0 = 0.012;
    double ic1 = 0.0;
    double ic2 = 0.0;
};

class OverdriveChannel
{
public:
    static constexpr double kShelfPivotHz = 666.0;

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        lowShelf666.prepare (sampleRate, kShelfPivotHz);
        highShelf666.prepare (sampleRate, kShelfPivotHz);
        reset();
    }

    void reset() noexcept
    {
        tsInHp.reset();
        tsClipHp.reset();
        tsFbLp.reset();
        tsToneLp.reset();
        tsToneShelf.reset();
        tsOutHp.reset();

        odrInHp.reset();
        odrGainHp.reset();
        odrPreLp.reset();
        odrShuntLp.reset();
        odrSpecLow.reset();
        odrSpecHigh.reset();
        odrPostLp.reset();
        odrOutHp.reset();

        lowShelf666.reset();
        highShelf666.reset();
    }

    inline float processSample (float input,
                                float drive01,
                                float tone01,
                                float lowShelfDb,
                                float highShelfDb,
                                float levelGain,
                                float odrMix,
                                bool bassCut) noexcept
    {
        const float vIn = input * 1.25f;

        float out = 0.0f;

        if (odrMix <= 0.0001f)
        {
            out = processTS808 (vIn, drive01, tone01, bassCut);
        }
        else if (odrMix >= 0.9999f)
        {
            out = processODR1 (vIn, drive01, tone01, bassCut);
        }
        else
        {
            const float y808 = processTS808 (vIn, drive01, tone01, bassCut);
            const float yOdr = processODR1 (vIn, drive01, tone01, bassCut);
            out = y808 * (1.0f - odrMix) + yOdr * odrMix;
        }

        // Post-clipping 666 Hz Split Butterworth Shelves (exact unity at 0 dB)
        out = lowShelf666.processLowShelf (out, lowShelfDb);
        out = highShelf666.processHighShelf (out, highShelfDb);

        // Output Level stage (plenty of clean boost to slam a Marshall front end)
        out *= levelGain;

        // Generous op-amp rail safety soft-ceiling (+12 dBFS headroom)
        constexpr float kRailCeiling = 4.0f;
        out = kRailCeiling * std::tanh (out / kRailCeiling);

        return out;
    }

private:
    static inline float solveShockleyDiode (float u, float alpha) noexcept
    {
        constexpr float kVth = 0.0452f;
        constexpr float kInvVth = 1.0f / kVth;

        const float sign = (u >= 0.0f) ? 1.0f : -1.0f;
        const float ua = std::abs (u);
        if (ua < 1.0e-10f)
            return 0.0f;

        const float vAsym = kVth * std::asinh (ua / alpha);
        float v = std::min (ua, vAsym);

        for (int iter = 0; iter < 5; ++iter)
        {
            const float x = std::min (v * kInvVth, 25.0f);
            const float sh = std::sinh (x);
            const float ch = std::cosh (x);
            const float f = v + alpha * sh - ua;
            const float df = 1.0f + (alpha * kInvVth) * ch;
            const float dv = f / df;
            v = std::max (0.0f, v - dv);
            if (std::abs (dv) < 1.0e-6f)
                break;
        }

        return sign * v;
    }

    inline float processTS808 (float vIn, float drive01, float tone01, bool bassCut) noexcept
    {
        constexpr float kIs = 2.52e-9f;

        const float x = tsInHp.processHP (vIn, bassCut ? 140.0f : 22.0f, fs);

        const float Rf = 51000.0f + std::pow (drive01, 1.35f) * 500000.0f;
        const float gainRatio = Rf / 4700.0f;

        const float vHp = tsClipHp.processHP (x, 720.5f, fs);
        const float u = gainRatio * vHp;
        const float alpha = 2.0f * Rf * kIs;

        float vDiode = solveShockleyDiode (u, alpha);
        vDiode = tsFbLp.processLP (vDiode, 6500.0f, fs);

        const float vStage = x + vDiode;

        const float fcLp = 1200.0f * std::pow (4.5f, tone01);
        float y = tsToneLp.processLP (vStage, fcLp, fs);
        y = tsToneShelf.processHighShelf (y, 950.0f, (tone01 - 0.45f) * 12.0f, fs);
        y = tsOutHp.processHP (y, 35.0f, fs);

        return y * 0.56f;
    }

    inline float processODR1 (float vIn, float drive01, float tone01, bool bassCut) noexcept
    {
        constexpr float kIs = 2.52e-9f;

        const float x = odrInHp.processHP (vIn, bassCut ? 220.0f : 38.0f, fs);

        const float odrGain = 2.2f + std::pow (drive01, 1.70f) * 58.0f;
        const float vGainPath = odrGainHp.processHP (x, 130.0f, fs);
        float vAmp = x + (odrGain - 1.0f) * vGainPath;

        vAmp = odrPreLp.processLP (vAmp, 5800.0f, fs);
        vAmp = 3.8f * std::tanh (vAmp / 3.8f);

        constexpr float kAlphaOdr = 2.0f * 10000.0f * kIs;
        float vClip = solveShockleyDiode (vAmp, kAlphaOdr);
        vClip = odrShuntLp.processLP (vClip, 5200.0f, fs);

        const float specNorm = (tone01 - 0.5f) * 2.0f;
        float y = odrSpecLow.processLowShelf (vClip, 150.0f, specNorm * 5.5f, fs);
        y = odrSpecHigh.processHighShelf (y, 2000.0f, specNorm * 8.0f, fs);
        y = odrPostLp.processLP (y, 6500.0f, fs);
        y = odrOutHp.processHP (y, 30.0f, fs);

        return y * 0.52f;
    }

    float fs = 176400.0f;

    TptOnePole tsInHp;
    TptOnePole tsClipHp;
    TptOnePole tsFbLp;
    TptOnePole tsToneLp;
    TptFirstOrderShelf tsToneShelf;
    TptOnePole tsOutHp;

    TptOnePole odrInHp;
    TptOnePole odrGainHp;
    TptOnePole odrPreLp;
    TptOnePole odrShuntLp;
    TptFirstOrderShelf odrSpecLow;
    TptFirstOrderShelf odrSpecHigh;
    TptOnePole odrPostLp;
    TptOnePole odrOutHp;

    TptButterworthShelf64 lowShelf666;
    TptButterworthShelf64 highShelf666;
};
