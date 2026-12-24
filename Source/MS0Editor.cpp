#include "MS0Editor.h"
#include "FactoryBank.h"
#include <complex>

namespace
{
using APVTS = juce::AudioProcessorValueTreeState;

// cible de modulation d'un parametre (memes numeros que la matrice du moteur) ; 0 = non modulable
int targetFor (const juce::String& id)
{
    static const std::pair<const char*, int> map[] = {
        { "position", 1 }, { "oscBPos", 2 }, { "cutoff", 3 }, { "resonance", 4 }, { "f2Cutoff", 21 }, { "f2Vowel", 22 },
        { "detune", 6 }, { "oscBLevel", 7 }, { "drive", 8 }, { "modAmount", 11 }, { "warpAmtA", 14 }, { "warpAmtB", 15 },
        { "fmAmount", 16 }, { "ringAmount", 17 }, { "distAmt", 18 }, { "noiseLevel", 19 }, { "fltEnvAmount", 10 },
        { "lfoRate", 23 }, { "lfo2Rate", 24 }, { "oscALevel", 25 },
        { "m3Freq", 26 }, { "m3Res", 27 }, { "m4Freq", 28 }, { "m4Res", 29 }, { "f2Res", 30 },
        { "lfo1Int", 31 }, { "lfo2Int", 32 }, { "lfo3Int", 33 }, { "lfo4Int", 34 },
        { "dw1Int", 35 }, { "dw2Int", 36 }, { "dw3Int", 37 }, { "dw4Int", 38 },
        { "fltExtra", 39 }, { "m3A", 40 }, { "m4A", 41 } };
    for (const auto& m : map)
        if (id == m.first)
            return m.second;
    return 0;
}

struct SrcDef { int src; const char* name; };
const SrcDef kSources[] = {
    { 1, "LFO 1" }, { 8, "LFO 2" }, { 14, "LFO 3" }, { 15, "LFO 4" }, { 2, "ENV MOD" }, { 3, "ENV FILTRE" }, { 13, "ENV PITCH" }, { 16, "DESSIN 1" }, { 19, "DESSIN 2" }, { 20, "DESSIN 3" }, { 21, "DESSIN 4" },
    { 7, "ALEA" }, { 9, "MACRO 1" }, { 10, "MACRO 2" }, { 11, "MACRO 3" }, { 12, "MACRO 4" }, { 4, "VELOCITE" }, { 5, "NOTE" }, { 6, "MOLETTE" }, { 17, "AFTERTOUCH" }, { 18, "SEQ" } };
}

//==============================================================================
struct MS0Editor::KnobComp : public juce::Component, public juce::DragAndDropTarget
{
    KnobComp (APVTS& s, const juce::String& id, const juce::String& text, juce::Colour accent) : paramId (id), target (targetFor (id))
    {
        slider.setSliderStyle (juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true);
        slider.setColour (juce::Slider::rotarySliderFillColourId, accent);
        slider.setPopupDisplayEnabled (true, true, nullptr);
        slider.addMouseListener (this, false);
        addAndMakeVisible (slider);
        label.setText (text, juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        label.setInterceptsMouseClicks (false, false);
        label.setColour (juce::Label::textColourId, Pal::dim);
        label.setFont (Pal::mono (10.0f));
        addAndMakeVisible (label);
        attachment = std::make_unique<APVTS::SliderAttachment> (s, id, slider);
    }

    void resized() override
    {
        auto r = getLocalBounds();
        label.setBounds (r.removeFromBottom (14));
        slider.setBounds (r);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu() && onRightClick)
            onRightClick (*this);
    }

    bool isInterestedInDragSource (const SourceDetails& d) override { return target > 0 && d.description.isInt(); }
    void itemDragEnter (const SourceDetails&) override { hover = true; repaint(); }
    void itemDragExit (const SourceDetails&) override  { hover = false; repaint(); }
    void itemDropped (const SourceDetails& d) override
    {
        hover = false;
        repaint();
        if (onDropSource)
            onDropSource ((int) d.description, target);
    }
    void paintOverChildren (juce::Graphics& g) override
    {
        if (hover)
        {
            g.setColour (juce::Colours::white.withAlpha (0.9f));
            g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (2.0f), 6.0f, 2.0f);
        }
    }

    juce::Slider slider;
    juce::Label label;
    std::unique_ptr<APVTS::SliderAttachment> attachment;
    juce::String paramId;
    int target = 0;
    bool hover = false;
    std::function<void (int, int)> onDropSource;
    std::function<void (KnobComp&)> onRightClick;
};

//==============================================================================
struct SourcePill : public juce::Component
{
    SourcePill (int s, const juce::String& n, juce::Colour c) : src (s), name (n), colour (c) {}
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (1.0f);
        g.setColour (colour.withAlpha (isMouseOver() ? 0.55f : 0.30f));
        g.fillRoundedRectangle (r, 5.0f);
        g.setColour (colour);
        g.drawRoundedRectangle (r, 5.0f, 1.2f);
        g.setColour (Pal::text);
        g.setFont (Pal::mono (9.5f, true));
        g.drawText (name, getLocalBounds(), juce::Justification::centred);
    }
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override  { repaint(); }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (e.getDistanceFromDragStart() < 4)
            return;
        if (auto* c = juce::DragAndDropContainer::findParentDragContainerFor (this))
            if (! c->isDragAndDropActive())
                c->startDragging (src, this);
    }
    int src;
    juce::String name;
    juce::Colour colour;
};

//==============================================================================
struct WaveView : public juce::Component
{
    WaveView (MonSyntheProcessor& p, bool b) : proc (p), forB (b) {}
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRoundedRectangle (r, 4.0f);
        const int table = (int) proc.apvts.getRawParameterValue (forB ? "tableB" : "tableA")->load();
        const float pos = proc.apvts.getRawParameterValue (forB ? "oscBPos" : "position")->load();
        const auto accent = Pal::role (forB ? 4 : 0);
        const auto& bank = proc.getBank();
        const int N = 180, frames = 14;
        auto inner = r.reduced (8.0f, 6.0f);
        const float shiftY = inner.getHeight() * 0.42f, amp = inner.getHeight() * 0.30f;

        auto drawFrame = [&] (float p, float yOff, float xOff, juce::Colour c, float thick)
        {
            juce::Path path;
            for (int i = 0; i <= N; ++i)
            {
                const float v = bank.getSample (table, p, 0, (double) i / (double) N);
                const float x = inner.getX() + xOff + (inner.getWidth() - 40.0f) * (float) i / (float) N;
                const float y = inner.getY() + inner.getHeight() - 8.0f - yOff - juce::jlimit (-1.2f, 1.2f, v) * amp;
                if (i == 0) path.startNewSubPath (x, y); else path.lineTo (x, y);
            }
            g.setColour (c);
            g.strokePath (path, juce::PathStrokeType (thick));
        };
        for (int k = 0; k < frames; ++k)
        {
            const float f = (float) k / (float) (frames - 1);
            drawFrame (f, shiftY * f * 0.9f, 36.0f * f, accent.withAlpha (0.22f), 1.0f);
        }
        drawFrame (pos, shiftY * pos * 0.9f, 36.0f * pos, accent.withAlpha (0.35f), 5.0f);
        drawFrame (pos, shiftY * pos * 0.9f, 36.0f * pos, accent.brighter (0.4f), 1.8f);
    }
    MonSyntheProcessor& proc;
    bool forB;
};

struct EnvView : public juce::Component
{
    EnvView (MonSyntheProcessor& p, juce::String a, juce::String d, juce::String s, juce::String rr, juce::Colour c)
        : proc (p), ids { a, d, s, rr }, colour (c) {}
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRoundedRectangle (r, 4.0f);
        auto v = [&] (int i) { return proc.apvts.getRawParameterValue (ids[(size_t) i])->load(); };
        const float a = std::sqrt (juce::jmax (0.001f, v (0))), d = std::sqrt (juce::jmax (0.001f, v (1))), rl = std::sqrt (juce::jmax (0.001f, v (3)));
        const float s = juce::jlimit (0.0f, 1.0f, v (2)), sus = 0.5f * (a + d + rl) * 0.4f + 0.12f;
        const float tot = a + d + sus + rl;
        auto in = r.reduced (6.0f);
        auto X = [&] (float t) { return in.getX() + in.getWidth() * t / tot; };
        auto Y = [&] (float l) { return in.getBottom() - in.getHeight() * l; };
        juce::Path p;
        p.startNewSubPath (X (0), Y (0));
        p.lineTo (X (a), Y (1));
        p.lineTo (X (a + d), Y (s));
        p.lineTo (X (a + d + sus), Y (s));
        p.lineTo (X (tot), Y (0));
        g.setColour (colour.withAlpha (0.2f));
        juce::Path fill (p); fill.closeSubPath();
        g.fillPath (fill);
        g.setColour (colour);
        g.strokePath (p, juce::PathStrokeType (1.8f));
    }
    MonSyntheProcessor& proc;
    std::array<juce::String, 4> ids;
    juce::Colour colour;
};

struct LfoView : public juce::Component
{
    LfoView (MonSyntheProcessor& p, juce::String sh, juce::String sy, juce::String rt, juce::String zn, juce::String it, juce::Colour c)
        : proc (p), shapeId (std::move (sh)), syncId (std::move (sy)), rateId (std::move (rt)), zoneId (std::move (zn)), intId (std::move (it)), colour (c) {}

    // memes formes que le moteur ; pour les deux formes « hasard » on montre des valeurs fixes (apercu)
    static float shapeAt (int shape, float ph, int cycle)
    {
        static const float rnd[8] = { 0.6f, -0.8f, 0.2f, 0.9f, -0.4f, -0.9f, 0.5f, -0.2f };
        switch (shape)
        {
            case 0:  return std::sin (ph * juce::MathConstants<float>::twoPi);
            case 1:  return 1.0f - 4.0f * std::abs (ph - 0.5f);
            case 2:  return 2.0f * ph - 1.0f;
            case 3:  return ph < 0.5f ? 1.0f : -1.0f;
            case 4:  return 1.0f - 2.0f * ph;
            case 5:  return rnd[cycle & 7];
            default: { const float a = rnd[cycle & 7], b = rnd[(cycle + 1) & 7]; return a + (b - a) * (ph * ph * (3.0f - 2.0f * ph)); }
        }
    }

    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRoundedRectangle (r, 4.0f);
        const int shape = juce::jlimit (0, 6, (int) proc.apvts.getRawParameterValue (shapeId)->load());
        const int sync = juce::jlimit (0, 8, (int) proc.apvts.getRawParameterValue (syncId)->load());
        static const float zoneMul[3] = { 1.0f, 10.0f, 50.0f };
        const float rate = proc.apvts.getRawParameterValue (rateId)->load() * zoneMul[juce::jlimit (0, 2, (int) proc.apvts.getRawParameterValue (zoneId)->load())];
        const float amp = juce::jlimit (0.0f, 1.0f, proc.apvts.getRawParameterValue (intId)->load());     // la hauteur du dessin suit l'intensite
        auto in = r.reduced (6.0f, 4.0f);
        in.removeFromTop (9.0f);                        // bande du haut : vitesse ou valeur de synchro
        const int cycles = shape >= 5 ? 4 : 2;
        auto Y = [&] (float v) { return in.getCentreY() - v * amp * in.getHeight() * 0.5f; };

        g.setColour (Pal::dim.withAlpha (0.35f));
        g.drawHorizontalLine ((int) in.getCentreY(), in.getX(), in.getRight());
        for (int k = 1; k < cycles; ++k)
            g.drawVerticalLine ((int) (in.getX() + in.getWidth() * (float) k / (float) cycles), in.getY(), in.getBottom());

        juce::Path p;
        const int n = juce::jmax (16, (int) in.getWidth() * 2);
        for (int i = 0; i <= n; ++i)
        {
            const float u = (float) i / (float) n, t = u * (float) cycles;
            const int k = juce::jmin (cycles - 1, (int) t);
            const float v = shapeAt (shape, t - (float) k, k);
            const float x = in.getX() + in.getWidth() * u;
            if (i == 0) p.startNewSubPath (x, Y (v)); else p.lineTo (x, Y (v));
        }
        g.setColour (colour);
        g.strokePath (p, juce::PathStrokeType (1.8f));

        // point qui court a la vraie vitesse du reglage (apercu : chaque note, elle, repart de son propre depart)
        static const double beats[] = { 0.0, 16.0, 8.0, 4.0, 2.0, 1.0, 0.5, 0.25, 0.125 };
        const double bpm = juce::jmax (20.0, proc.getHostBpm());
        const double f = sync == 0 ? (double) rate : (bpm / 60.0) / beats[sync];
        const double secs = juce::Time::getMillisecondCounterHiRes() * 0.001;
        const double pos = std::fmod (secs * f / (double) cycles, 1.0);
        const float t = (float) (pos * cycles);
        const int k = juce::jmin (cycles - 1, (int) t);
        const float x = in.getX() + in.getWidth() * (float) pos;
        g.setColour (juce::Colours::white);
        g.fillEllipse (x - 3.5f, Y (shapeAt (shape, t - (float) k, k)) - 3.5f, 7.0f, 7.0f);

        g.setFont (Pal::mono (9.0f));
        g.setColour (Pal::text.withAlpha (0.85f));
        g.drawText (sync == 0 ? juce::String (rate, rate < 100.0f ? 2 : 0) + " Hz" : MonSyntheProcessor::lfoSyncNames()[sync],
                    r.toNearestInt().reduced (6, 2), juce::Justification::topRight);
    }
    MonSyntheProcessor& proc;
    juce::String shapeId, syncId, rateId, zoneId, intId;
    juce::Colour colour;
};

//==============================================================================
// Petit composant cliquable dessine par une fonction (tuiles de la chaine soustractive)
struct ClickPanel : public juce::Component
{
    std::function<void (juce::Graphics&, juce::Rectangle<int>)> onPaint;
    std::function<void()> onClick;
    void paint (juce::Graphics& g) override { if (onPaint) onPaint (g, getLocalBounds()); }
    void mouseDown (const juce::MouseEvent&) override { if (onClick) onClick(); }
};

//==============================================================================
// Reponse en frequence de toute la chaine soustractive (approximation lisible : filtres 1 et 2, modules 3 et 4, dans l'ordre choisi)
struct ChainView : public juce::Component
{
    explicit ChainView (MonSyntheProcessor& p) : proc (p) {}

    float v (const char* id) const { return proc.apvts.getRawParameterValue (id)->load(); }

    // reponse d'un filtre a 2 poles : 0 passe-bas, 1 passe-haut, 2 passe-bande, 3 coupe-bande
    static float mag2 (int kind, float f, float fc, float q)
    {
        const float r = f / juce::jmax (1.0f, fc);
        const float a = 1.0f - r * r, b = r / juce::jmax (0.35f, q);
        const float den = std::sqrt (a * a + b * b) + 1.0e-6f;
        switch (kind)
        {
            case 0:  return 1.0f / den;
            case 1:  return (r * r) / den;
            case 2:  return b / den;
            default: return std::abs (a) / den;
        }
    }

    float filter1 (float f) const
    {
        const int t = (int) v ("filterType");
        const float fc = v ("cutoff"), q = v ("resonance"), ex = v ("fltExtra");
        switch (t)
        {
            case 0:  return mag2 (0, f, fc, q);
            case 1:  return mag2 (0, f, fc, q) * mag2 (0, f, fc, 0.71f);
            case 2:  return mag2 (1, f, fc, q);
            case 3:  return mag2 (2, f, fc, q);
            case 4:  return mag2 (3, f, fc, q);
            case 5:
            {
                const float fb = juce::jlimit (0.0f, 0.93f, 0.25f + (q - 0.5f) * 0.07f);
                return (1.0f - 0.5f * fb) / std::sqrt (1.0f + fb * fb - 2.0f * fb * std::cos (juce::MathConstants<float>::twoPi * f / juce::jmax (40.0f, fc)));
            }
            case 8:  return mag2 (0, f, fc, q);
            case 9:  return mag2 (2, f, fc, q);
            case 10: return mag2 (1, f, fc, q);
            case 12:
            {
                const float hp = 20.0f * std::pow (100.0f, ex), r = f / hp;
                return mag2 (0, f, fc, q) * (r / std::sqrt (1.0f + r * r));
            }
            case 13:
            {
                const float wl = ex <= 0.5f ? 1.0f : 2.0f * (1.0f - ex), wh = ex <= 0.5f ? 2.0f * ex : 1.0f;
                const float r = f / juce::jmax (1.0f, fc), a = 1.0f - r * r, b = r / juce::jmax (0.5f, q);
                return std::abs (wl - wh * r * r) / (std::sqrt (a * a + b * b) + 1.0e-6f);
            }
            default: return mag2 (0, f, fc, q) * mag2 (0, f, fc, 0.9f);       // echelle, diode, sale, cascade, OTA : passe-bas a 4 poles
        }
    }

    float filter2 (float f) const
    {
        const int t = (int) v ("f2Type");
        const float fc = v ("f2Cutoff"), q = v ("f2Res");
        switch (t)
        {
            case 1:  return mag2 (0, f, fc, q);
            case 2:  return mag2 (1, f, fc, q);
            case 3:  return mag2 (2, f, fc, q);
            case 4:  return mag2 (3, f, fc, q);
            case 5:
            {
                static const float vw[5][3] = { { 800.0f, 1150.0f, 2900.0f }, { 400.0f, 1600.0f, 2700.0f }, { 350.0f, 1700.0f, 2700.0f },
                                                { 450.0f, 800.0f, 2830.0f }, { 325.0f, 700.0f, 2700.0f } };
                static const float vg[3] = { 1.6f, 1.2f, 0.8f };
                const float pos = juce::jlimit (0.0f, 1.0f, v ("f2Vowel")) * 4.0f;
                const int i0 = juce::jlimit (0, 3, (int) pos);
                const float fr = pos - (float) i0, shift = juce::jlimit (0.25f, 4.0f, fc / 1000.0f);
                float sum = 0.0f;
                for (int k = 0; k < 3; ++k)
                    sum += vg[k] * mag2 (2, f, (vw[i0][k] * (1.0f - fr) + vw[i0 + 1][k] * fr) * shift, 2.0f + q * 2.5f);
                return sum;
            }
            default: return 1.0f;
        }
    }

    float biquadMag (const ms::Biquad& b, float f) const
    {
        const double w = 6.283185307179586 * (double) f / 48000.0;
        const std::complex<double> z1 (std::cos (-w), std::sin (-w)), z2 = z1 * z1;
        const auto num = (double) b.b0 + (double) b.b1 * z1 + (double) b.b2 * z2;
        const auto den = 1.0 + (double) b.a1 * z1 + (double) b.a2 * z2;
        return (float) (std::abs (num) / juce::jmax (1.0e-9, std::abs (den)));
    }

    float module (int k, float f) const
    {
        const int t = (int) v (mkids::type[k]);
        const float fc = v (mkids::freq[k]), q = v (mkids::res[k]);
        ms::Biquad b0, b1, b2;
        const double sr = 48000.0;
        switch (t)
        {
            case 1:
                b0.lowShelf (sr, juce::jmax (40.0f, fc * 0.25f), (v (mkids::a[k]) - 0.5) * 30.0);
                b1.peak (sr, fc, 0.4 + q * 0.6, (v (mkids::b[k]) - 0.5) * 30.0);
                b2.highShelf (sr, juce::jmin (18000.0f, fc * 4.0f), (v (mkids::c[k]) - 0.5) * 30.0);
                return biquadMag (b0, f) * biquadMag (b1, f) * biquadMag (b2, f);
            case 2:  b0.notch (sr, fc, 0.5 + q * 0.5); return biquadMag (b0, f);
            case 3:  b0.highpass (sr, fc, 0.707 + (q - 0.5) * 0.35); return biquadMag (b0, f);
            case 4:  b0.highpass (sr, fc, 0.5412); b1.highpass (sr, fc, 1.3066 + (q - 0.5) * 0.35); return biquadMag (b0, f) * biquadMag (b1, f);
            case 5:  b0.lowpass (sr, fc, 0.707 + (q - 0.5) * 0.35); return biquadMag (b0, f);
            case 6:  b0.lowpass (sr, fc, 0.5412); b1.lowpass (sr, fc, 1.3066 + (q - 0.5) * 0.35); return biquadMag (b0, f) * biquadMag (b1, f);
            case 7:
            {
                const float hp = 20.0f * std::pow (100.0f, v (mkids::a[k])), r = f / hp;
                return mag2 (0, f, fc, q) * (r / std::sqrt (1.0f + r * r));
            }
            case 8:
            {
                const float ex = v (mkids::a[k]);
                const float wl = ex <= 0.5f ? 1.0f : 2.0f * (1.0f - ex), wh = ex <= 0.5f ? 2.0f * ex : 1.0f;
                const float r = f / juce::jmax (1.0f, fc), a = 1.0f - r * r, bb = r / juce::jmax (0.5f, q);
                return std::abs (wl - wh * r * r) / (std::sqrt (a * a + bb * bb) + 1.0e-6f);
            }
            case 9:  return mag2 (0, f, fc, q) * mag2 (0, f, fc, 0.9f);
            case 10: b0.notch (sr, fc, juce::jmin (20.0f, 2.0f + q * 2.0f)); return biquadMag (b0, f);
            default: return 1.0f;
        }
    }

    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRoundedRectangle (r, 4.0f);
        auto in = r.reduced (4.0f, 4.0f);
        const float lo = -30.0f, hi = 24.0f;
        auto X = [&] (float f) { return in.getX() + in.getWidth() * std::log (f / 20.0f) / std::log (1000.0f); };
        auto Y = [&] (float db) { return in.getBottom() - in.getHeight() * (juce::jlimit (lo, hi, db) - lo) / (hi - lo); };

        g.setColour (Pal::dim.withAlpha (0.30f));
        g.drawHorizontalLine ((int) Y (0.0f), in.getX(), in.getRight());
        for (float f : { 100.0f, 1000.0f, 10000.0f })
            g.drawVerticalLine ((int) X (f), in.getY(), in.getBottom());
        g.setColour (Pal::dim.withAlpha (0.7f));
        g.setFont (Pal::mono (8.0f));
        g.drawText ("100", (int) X (100.0f) + 2, (int) in.getBottom() - 10, 28, 9, juce::Justification::left);
        g.drawText ("1k", (int) X (1000.0f) + 2, (int) in.getBottom() - 10, 28, 9, juce::Justification::left);
        g.drawText ("10k", (int) X (10000.0f) + 2, (int) in.getBottom() - 10, 28, 9, juce::Justification::left);

        const auto order = chainOrderFromIndex ((int) v ("chainOrd"));
        const bool f2Par = v ("f2Mode") > 0.5f;
        const float f2Mix = v ("f2Mix");
        const int n = juce::jmax (32, (int) in.getWidth());
        juce::Path p;
        for (int i = 0; i <= n; ++i)
        {
            const float f = 20.0f * std::pow (1000.0f, (float) i / (float) n);
            float cum = 1.0f, prevIn = 1.0f;
            for (int pos = 0; pos < 4; ++pos)
            {
                const float inHere = cum;
                const int m = order[(size_t) pos];
                if (m == 0)
                    cum *= filter1 (f);
                else if (m == 1)
                {
                    if ((int) v ("f2Type") > 0)
                    {
                        const float h2 = filter2 (f);
                        cum = f2Par ? (1.0f - f2Mix) * cum + f2Mix * h2 * prevIn : cum * ((1.0f - f2Mix) + f2Mix * h2);
                    }
                }
                else
                {
                    const float mx = v (mkids::mix[m - 2]);
                    cum *= (1.0f - mx) + mx * module (m - 2, f);
                }
                prevIn = inHere;
            }
            const float db = 20.0f * std::log10 (juce::jmax (1.0e-4f, cum));
            const float x = in.getX() + in.getWidth() * (float) i / (float) n;
            if (i == 0) p.startNewSubPath (x, Y (db)); else p.lineTo (x, Y (db));
        }
        juce::Path fill (p);
        fill.lineTo (in.getRight(), in.getBottom());
        fill.lineTo (in.getX(), in.getBottom());
        fill.closeSubPath();
        g.setColour (Pal::role (1).withAlpha (0.18f));
        g.fillPath (fill);
        g.setColour (Pal::role (1));
        g.strokePath (p, juce::PathStrokeType (1.8f));
    }
    MonSyntheProcessor& proc;
};

//==============================================================================
// EQ final : courbe des 8 bandes ; clic = choisir une bande, glisser = frequence et gain, double-clic = activer / couper, molette = Q
struct EqGraph : public juce::Component
{
    explicit EqGraph (MonSyntheProcessor& p) : proc (p) {}
    std::function<void (int)> onSelect;
    int sel = 0;

    static constexpr float gR = 18.0f;
    float xOf (float f) const { return (float) getWidth() * std::log (f / 20.0f) / std::log (1000.0f); }
    float fOf (float x) const { return 20.0f * std::pow (1000.0f, juce::jlimit (0.0f, 1.0f, x / (float) getWidth())); }
    float yOf (float db) const { return (float) getHeight() * (0.5f - db / (2.0f * gR)); }
    float rawv (const juce::String& id) const { return proc.apvts.getRawParameterValue (id)->load(); }
    void setv (const juce::String& id, float plain)
    {
        if (auto* q = proc.apvts.getParameter (id))
            q->setValueNotifyingHost (q->convertTo0to1 (plain));
    }
    static juce::String bid (int b, const char* what) { return "eq" + juce::String (b + 1) + what; }
    bool hasGain (int b) const { const int t = (int) rawv (bid (b, "Type")); return t == 1 || t == 2 || t == 3; }

    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRoundedRectangle (r, 4.0f);
        g.setColour (Pal::dim.withAlpha (0.30f));
        g.drawHorizontalLine ((int) yOf (0.0f), 0.0f, r.getRight());
        for (float f : { 100.0f, 1000.0f, 10000.0f })
            g.drawVerticalLine ((int) xOf (f), 0.0f, r.getBottom());
        g.setColour (Pal::dim.withAlpha (0.7f));
        g.setFont (Pal::mono (8.0f));
        g.drawText ("100", (int) xOf (100.0f) + 2, getHeight() - 10, 28, 9, juce::Justification::left);
        g.drawText ("1k", (int) xOf (1000.0f) + 2, getHeight() - 10, 28, 9, juce::Justification::left);
        g.drawText ("10k", (int) xOf (10000.0f) + 2, getHeight() - 10, 28, 9, juce::Justification::left);

        std::array<juce::dsp::IIR::Coefficients<float>::Ptr, 8> co;
        for (int b = 0; b < 8; ++b)
            if (rawv (bid (b, "On")) > 0.5f)
                co[(size_t) b] = makeEqCoefficients ((int) rawv (bid (b, "Type")), 48000.0, rawv (bid (b, "Freq")), rawv (bid (b, "Gain")), rawv (bid (b, "Q")));

        juce::Path p;
        const int n = juce::jmax (32, getWidth() / 2);
        for (int i = 0; i <= n; ++i)
        {
            const float x = (float) getWidth() * (float) i / (float) n;
            const double f = (double) fOf (x);
            double db = 0.0;
            for (auto& c : co)
                if (c != nullptr)
                    db += 20.0 * std::log10 (juce::jmax (1.0e-6, c->getMagnitudeForFrequency (f, 48000.0)));
            const float y = yOf (juce::jlimit (-gR, gR, (float) db));
            if (i == 0) p.startNewSubPath (x, y); else p.lineTo (x, y);
        }
        g.setColour (Pal::role (3));
        g.strokePath (p, juce::PathStrokeType (1.8f));

        for (int b = 0; b < 8; ++b)
        {
            const bool on = rawv (bid (b, "On")) > 0.5f;
            const float x = xOf (rawv (bid (b, "Freq"))), y = hasGain (b) ? yOf (rawv (bid (b, "Gain"))) : yOf (0.0f);
            const float rad = b == sel ? 6.0f : 4.5f;
            g.setColour (on ? Pal::role (b == sel ? 0 : 3) : Pal::dim.withAlpha (0.6f));
            if (on) g.fillEllipse (x - rad, y - rad, rad * 2.0f, rad * 2.0f);
            else    g.drawEllipse (x - rad, y - rad, rad * 2.0f, rad * 2.0f, 1.2f);
            g.setColour (Pal::text);
            g.setFont (Pal::mono (8.0f, true));
            g.drawText (juce::String (b + 1), (int) x - 6, (int) y - 17, 12, 10, juce::Justification::centred);
        }
    }

    int nearest (juce::Point<float> pt) const
    {
        int best = -1;
        float bd = 16.0f;
        for (int b = 0; b < 8; ++b)
        {
            const float x = xOf (rawv (bid (b, "Freq"))), y = hasGain (b) ? yOf (rawv (bid (b, "Gain"))) : yOf (0.0f);
            const float d = pt.getDistanceFrom (juce::Point<float> (x, y));
            if (d < bd) { bd = d; best = b; }
        }
        return best;
    }
    void mouseDown (const juce::MouseEvent& e) override
    {
        drag = nearest (e.position);
        if (drag >= 0) { sel = drag; if (onSelect) onSelect (drag); repaint(); }
    }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (drag < 0) return;
        if (rawv (bid (drag, "On")) < 0.5f) setv (bid (drag, "On"), 1.0f);
        setv (bid (drag, "Freq"), juce::jlimit (20.0f, 20000.0f, fOf (e.position.x)));
        if (hasGain (drag))
            setv (bid (drag, "Gain"), juce::jlimit (-15.0f, 15.0f, (0.5f - e.position.y / (float) getHeight()) * 2.0f * gR));
        repaint();
    }
    void mouseDoubleClick (const juce::MouseEvent& e) override
    {
        const int b = nearest (e.position);
        if (b >= 0) { setv (bid (b, "On"), rawv (bid (b, "On")) > 0.5f ? 0.0f : 1.0f); repaint(); }
    }
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wd) override
    {
        setv (bid (sel, "Q"), juce::jlimit (0.1f, 10.0f, rawv (bid (sel, "Q")) * std::exp (wd.deltaY * 0.6f)));
        repaint();
    }
    MonSyntheProcessor& proc;
    int drag = -1;
};

//==============================================================================
// Grille du sequenceur : une rangee de declencheurs (on/off) + une voie editable (note, velocite, duree, proba, glisse, mod)
struct SeqGrid : public juce::Component
{
    explicit SeqGrid (MonSyntheProcessor& p) : proc (p) {}

    int lane = StepSequencerData::laneNote;
    int page = 0;

    int bars() const { return juce::jlimit (1, StepSequencerData::maxBars, (int) proc.apvts.getRawParameterValue ("seqBars")->load() + 1); }
    int stepAt (int x) const { return page * 16 + juce::jlimit (0, 15, x * 16 / juce::jmax (1, getWidth())); }
    static constexpr int trigH = 26, gap = 4;

    void valueRange (int& lo, int& hi) const
    {
        StepSequencerData::laneRange (lane, lo, hi);
        if (lane == StepSequencerData::laneNote) { lo = 36; hi = 84; }
    }

    void paint (juce::Graphics& g) override
    {
        auto& sq = proc.sequencer;
        const int w = getWidth(), h = getHeight(), colW = w / 16;
        const int playing = proc.currentStep.load();
        const int length = bars() * 16;
        const auto accent = Pal::role (lane == 0 ? 0 : lane == 1 ? 1 : lane == 2 ? 2 : lane == 3 ? 3 : lane == 4 ? 4 : 5);
        int lo = 0, hi = 1;
        valueRange (lo, hi);

        for (int i = 0; i < 16; ++i)
        {
            const int s = page * 16 + i;
            const bool inLen = s < length, on = sq.on[(size_t) s].load();
            const float dim = inLen ? 1.0f : 0.35f;
            const int x = i * colW;
            auto trig = juce::Rectangle<float> ((float) x + 2.0f, 1.0f, (float) colW - 4.0f, (float) trigH - 2.0f);
            g.setColour (((i / 4) & 1 ? Pal::panel.brighter (0.25f) : Pal::panel.brighter (0.12f)).withAlpha (dim));
            g.fillRoundedRectangle (trig, 4.0f);
            if (on)
            {
                g.setColour (Pal::role (0).withAlpha (0.85f * dim));
                g.fillRoundedRectangle (trig.reduced (3.0f), 3.0f);
            }
            if (s == playing)
            {
                g.setColour (juce::Colours::white);
                g.drawRoundedRectangle (trig, 4.0f, 2.0f);
            }

            auto col = juce::Rectangle<float> ((float) x + 2.0f, (float) trigH + gap, (float) colW - 4.0f, (float) h - trigH - gap - 1.0f);
            g.setColour (Pal::panel.darker (0.4f).withAlpha (dim));
            g.fillRoundedRectangle (col, 3.0f);
            const int v = sq.get (lane, s);
            if (lane == StepSequencerData::laneSlide)
            {
                if (v)
                {
                    g.setColour (accent.withAlpha (0.9f * dim));
                    g.fillEllipse (col.getCentreX() - 7.0f, col.getCentreY() - 7.0f, 14.0f, 14.0f);
                }
            }
            else
            {
                const float f = juce::jlimit (0.0f, 1.0f, (float) (v - lo) / (float) juce::jmax (1, hi - lo));
                auto bar = col.withTrimmedTop (col.getHeight() * (1.0f - f)).reduced (2.0f, 0.0f);
                g.setColour (accent.withAlpha ((on ? 0.9f : 0.35f) * dim));
                g.fillRoundedRectangle (bar, 2.0f);
                g.setColour (Pal::text.withAlpha (dim));
                g.setFont (Pal::mono (9.5f, true));
                const juce::String txt = lane == StepSequencerData::laneNote ? juce::MidiMessage::getMidiNoteName (v, true, true, 3) : juce::String (v);
                g.drawText (txt, col.toNearestInt().withHeight (13), juce::Justification::centred);
            }
        }
    }

    void apply (const juce::MouseEvent& e, bool first)
    {
        auto& sq = proc.sequencer;
        const int s = stepAt (e.x);
        if (first)
        {
            dragTrig = e.y < trigH;
            dragVal = ! sq.on[(size_t) s].load();
            dragSlide = ! sq.slide[(size_t) s].load();
        }
        if (dragTrig)
        {
            sq.on[(size_t) s] = dragVal;
            ++sq.revision;
        }
        else if (lane == StepSequencerData::laneSlide)
            sq.set (lane, s, dragSlide ? 1 : 0);
        else
        {
            int lo = 0, hi = 1;
            valueRange (lo, hi);
            const float f = 1.0f - juce::jlimit (0.0f, 1.0f, (float) (e.y - trigH - gap) / (float) juce::jmax (1, getHeight() - trigH - gap - 1));
            sq.set (lane, s, lo + (int) std::lround (f * (float) (hi - lo)));
            if (lane == StepSequencerData::laneNote && ! sq.on[(size_t) s].load())
                sq.on[(size_t) s] = true;
        }
        repaint();
    }

    void mouseDown (const juce::MouseEvent& e) override { apply (e, true); }
    void mouseDrag (const juce::MouseEvent& e) override { apply (e, false); }
    void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wd) override
    {
        auto& sq = proc.sequencer;
        const int s = stepAt (e.x);
        const int dir = wd.deltaY > 0 ? 1 : -1;
        const int unit = lane == StepSequencerData::laneNote ? (e.mods.isShiftDown() ? 12 : 1) : (e.mods.isShiftDown() ? 10 : 2);
        sq.set (lane, s, sq.get (lane, s) + dir * unit);
        repaint();
    }

    MonSyntheProcessor& proc;
    bool dragTrig = false, dragVal = false, dragSlide = false;
};

//==============================================================================
struct MS0Editor::Content : public juce::Component
{
    struct Panel { juce::Rectangle<int> r; juce::String title; int role; };

    Content (MonSyntheProcessor& p) : proc (p), apvts (p.apvts)
    {
        setLookAndFeel (nullptr);
        buildHeader();
        buildOsc (false, 8);
        buildOsc (true, 352);
        buildMixer();
        buildChain();
        buildVoice();
        buildModulators();
        buildSeq();
        buildRoutes();
        buildDraw();
        buildFx();
        buildKeyboard();
        updateVisibility();
    }

    //------------------------------------------------------------ helpers
    float raw (const juce::String& id) const { return apvts.getRawParameterValue (id)->load(); }

    void setParam (const juce::String& id, float plain)
    {
        if (auto* q = apvts.getParameter (id))
            q->setValueNotifyingHost (q->convertTo0to1 (plain));
    }

    KnobComp* knob (const juce::String& id, const juce::String& text, int x, int y, int role, std::vector<KnobComp*>* group = nullptr)
    {
        auto* k = new KnobComp (apvts, id, text, Pal::role (role));
        knobs.add (k);
        addAndMakeVisible (k);
        k->setBounds (x, y, 60, 76);
        k->onDropSource = [this] (int src, int target) { assignRoute (src, target); };
        k->onRightClick = [this] (KnobComp& kc) { routeMenu (kc); };
        if (group != nullptr) group->push_back (k);
        return k;
    }

    juce::ComboBox* combo (const juce::String& id, int x, int y, int w, std::vector<juce::Component*>* group = nullptr)
    {
        auto* c = new juce::ComboBox();
        combos.add (c);
        if (auto* cp = dynamic_cast<juce::AudioParameterChoice*> (apvts.getParameter (id)))
            c->addItemList (cp->choices, 1);
        addAndMakeVisible (c);
        c->setBounds (x, y, w, 22);
        comboAtt.push_back (std::make_unique<APVTS::ComboBoxAttachment> (apvts, id, *c));
        if (group != nullptr) group->push_back (c);
        return c;
    }

    juce::TextButton* button (const juce::String& text, int x, int y, int w, int h, std::function<void()> fn)
    {
        auto* b = new juce::TextButton (text);
        buttons.add (b);
        addAndMakeVisible (b);
        b->setBounds (x, y, w, h);
        b->onClick = std::move (fn);
        b->setColour (juce::TextButton::buttonOnColourId, Pal::role (0));      // bouton choisi : fond et trait cyan
        return b;
    }

    //------------------------------------------------------------ routes de modulation
    static constexpr int numSlots = SynthVoice::numMixSlots;
    static constexpr int lfoColW = 140;
    static int lfoColX (int l) { return 16 + l * 146; }

    // message court affiche dans l'en-tete du panneau MODULATEURS (ex. « 12 routes pleines »)
    void flashMessage (const juce::String& text, bool ok = false)
    {
        modMsg = text;
        modMsgOk = ok;
        modMsgUntil = juce::Time::getMillisecondCounter() + 4500;
        repaint();
    }
    int usedRoutes() const
    {
        int n = 0;
        for (int s = 1; s <= numSlots; ++s)
        {
            const juce::String m = "mx" + juce::String (s);
            if ((int) raw (m + "Src") > 0 && (int) raw (m + "Dst") > 0 && std::abs (raw (m + "Amt")) > 0.001f)
                ++n;
        }
        return n;
    }

    void assignRoute (int src, int target)
    {
        int free = -1;
        for (int s = 1; s <= numSlots; ++s)
        {
            const juce::String n = "mx" + juce::String (s);
            const int ss = (int) raw (n + "Src"), dd = (int) raw (n + "Dst");
            if (ss == src && dd == target && std::abs (raw (n + "Amt")) > 0.001f) { setParam (n + "Amt", 0.5f); repaint(); return; }
            if (free < 0 && (ss == 0 || std::abs (raw (n + "Amt")) < 0.001f)) free = s;
        }
        if (free > 0)
        {
            const juce::String n = "mx" + juce::String (free);
            setParam (n + "Src", (float) src);
            setParam (n + "Dst", (float) target);
            setParam (n + "Amt", 0.5f);
        }
        else
            flashMessage ("12 ROUTES PLEINES : retire-en une (onglet ROUTES, bouton x)");
        repaint();
    }

    void routeMenu (KnobComp& kc)
    {
        if (kc.target == 0)
            return;
        const auto names = MonSyntheProcessor::modSourceNames();
        juce::PopupMenu menu;
        menu.addSectionHeader ("MODULATION  " + MonSyntheProcessor::modTargetNames()[kc.target]);
        static const float amts[] = { -1.0f, -0.75f, -0.5f, -0.25f, 0.25f, 0.5f, 0.75f, 1.0f };
        for (int s = 1; s <= numSlots; ++s)
        {
            const juce::String n = "mx" + juce::String (s);
            const int src = (int) raw (n + "Src");
            if (src > 0 && (int) raw (n + "Dst") == kc.target && std::abs (raw (n + "Amt")) > 0.001f)
            {
                juce::PopupMenu sub;
                for (int k = 0; k < 8; ++k)
                    sub.addItem (1 + s * 100 + 1 + k, juce::String ((int) (amts[k] * 100)) + " %");
                sub.addSeparator();
                sub.addItem (1 + s * 100, "Retirer");
                menu.addSubMenu (names[src] + "   " + juce::String ((int) (raw (n + "Amt") * 100)) + " %", sub);
            }
        }
        juce::PopupMenu add;
        for (const auto& sd : kSources)
            add.addItem (5000 + sd.src, sd.name);
        menu.addSubMenu ("Ajouter une source", add);
        const int target = kc.target;
        juce::Component::SafePointer<Content> safe (this);
        menu.showMenuAsync (juce::PopupMenu::Options(), [safe, target] (int res)
        {
            if (safe == nullptr || res == 0) return;
            auto* c = safe.getComponent();
            if (res >= 5000) { c->assignRoute (res - 5000, target); return; }
            const int s = (res - 1) / 100, code = (res - 1) % 100;
            const juce::String n = "mx" + juce::String (s);
            if (code == 0) { c->setParam (n + "Amt", 0.0f); c->setParam (n + "Src", 0.0f); }
            else c->setParam (n + "Amt", amts[code - 1]);
            c->repaint();
        });
    }

    //------------------------------------------------------------ construction des modules
    void tableButton (bool forB, int x, int y, int w)
    {
        const juce::String id = forB ? "tableB" : "tableA";
        auto* b = button ("", x, y, w, 24, {});
        tableButtons.add (b);
        tableBtnForB.push_back (forB);
        b->onClick = [this, id, b]
        {
            const auto names = WavetableBank::tableNames();
            juce::PopupMenu menu;
            for (int c = 0; c < tablelab::numCategories(); ++c)
            {
                juce::PopupMenu sub;
                for (int t = 0; t < tablelab::numTables; ++t)
                    if (juce::String (tablelab::info (t).category) == tablelab::categoryName (c))
                        sub.addItem (1 + t, names[t], true, (int) raw (id) == t);
                menu.addSubMenu (tablelab::categoryName (c), sub);
            }
            juce::PopupMenu ak;
            for (int t = WavetableBank::numClassic; t < WavetableBank::numTables; ++t)
                ak.addItem (1 + t, names[t], true, (int) raw (id) == t);
            menu.addSubMenu ("AKWF (CC0)", ak);
            juce::PopupMenu us;
            for (int t = WavetableBank::numTables; t < WavetableBank::totalTables; ++t)
            {
                const int slot = t - WavetableBank::numTables;
                const bool loaded = proc.getUserTableName (slot) != "(vide)";
                us.addItem (1 + t, "FICHIER " + juce::String (slot + 1) + " : " + proc.getUserTableName (slot), loaded, (int) raw (id) == t);
            }
            us.addSeparator();
            for (int slot = 0; slot < WavetableBank::numUserTables; ++slot)
                us.addItem (9001 + slot, "Charger un fichier (.wav .aif .flac) dans l'emplacement " + juce::String (slot + 1) + "...");
            menu.addSubMenu ("MES FICHIERS", us);
            juce::Component::SafePointer<Content> safe (this);
            menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (b), [safe, id] (int r)
            {
                if (safe == nullptr || r <= 0) return;
                if (r >= 9001) { safe->chooseUserFile (r - 9001, id); return; }
                safe->setParam (id, (float) (r - 1));
                safe->refreshTexts();
            });
        };
    }

    // choisir un fichier audio pour l'emplacement perso `slot` ; la table est ensuite selectionnee sur l'oscillateur concerne
    void chooseUserFile (int slot, const juce::String& paramId)
    {
        chooser = std::make_unique<juce::FileChooser> ("Choisir un fichier audio (table d'onde)", juce::File(), "*.wav;*.aif;*.aiff;*.flac");
        juce::Component::SafePointer<Content> safe (this);
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                              [safe, slot, paramId] (const juce::FileChooser& fc)
                              {
                                  const auto f = fc.getResult();
                                  if (safe != nullptr && f.existsAsFile())
                                      safe->loadUserFile (slot, f, paramId);
                              });
    }

    void loadUserFile (int slot, const juce::File& file, const juce::String& paramId)
    {
        juce::String error;
        if (proc.loadUserWavetable (slot, file, error))
        {
            setParam (paramId, (float) (WavetableBank::numTables + slot));
            flashMessage ("FICHIER " + juce::String (slot + 1) + " CHARGE : " + proc.getUserTableName (slot), true);
            refreshTexts();
        }
        else
            juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "MS1 : fichier non charge",
                                                    error.isNotEmpty() ? error : juce::String ("Import impossible."));
    }

    void buildOsc (bool forB, int x0)
    {
        const int role = forB ? 4 : 0;
        panels.push_back ({ { x0, 54, 340, 248 }, forB ? "OSCILLATEUR B" : "OSCILLATEUR A", role });
        tableButton (forB, x0 + 8, 80, 200);
        combo (forB ? "warpModeB" : "warpModeA", x0 + 214, 81, 118);
        auto* w = new WaveView (proc, forB);
        waves.add (w);
        addAndMakeVisible (w);
        w->setBounds (x0 + 8, 108, 324, 98);
        const int y = 214;
        knob (forB ? "oscBPos" : "position",  "POSITION", x0 + 6,   y, role);
        knob (forB ? "warpAmtB" : "warpAmtA", "WARP",     x0 + 70,  y, role);
        knob (forB ? "oscBOct" : "oscAOct",   "OCTAVE",   x0 + 134, y, role);
        knob (forB ? "oscBTune" : "oscATune", "ACCORD",   x0 + 198, y, role);
        knob (forB ? "oscBLevel" : "oscALevel", "NIVEAU", x0 + 262, y, role);
    }

    //------------------------------------------------------------ rangee 1 (droite) : sources supplementaires, puis FM / hauteur
    void buildMixer()
    {
        panels.push_back ({ { 696, 54, 496, 122 }, "SOURCES  :  BRUIT  /  SUB  /  CORDE  /  RESO", 2 });
        combo ("noiseType", 704, 76, 130);
        const char* r1[][2] = { { "noiseLevel", "BRUIT" }, { "noiseTone", "TON" }, { "noiseDecay", "DECAY" }, { "subLevel", "SUB" },
                                { "strLevel", "CORDE" }, { "strDecay", "DUREE" }, { "rsLevel", "RESO" }, { "rsDecay", "DUREE" } };
        for (int i = 0; i < 8; ++i)
            knob (r1[i][0], r1[i][1], 700 + i * 61, 98, 2);

        panels.push_back ({ { 696, 180, 496, 122 }, "FM  /  RING  /  AM     et     HAUTEUR  /  DEPART", 4 });
        combo ("fmMode", 704, 202, 130);
        combo ("phaseMode", 842, 202, 130);
        const char* r2[][2] = { { "fmAmount", "FM" }, { "fmRatio", "RATIO" }, { "fmEnv", "ENV FM" }, { "ringAmount", "RING" },
                                { "amAmount", "AM" }, { "pitchEnvAmt", "ENV PITCH" }, { "pitchEnvDecay", "DUREE" }, { "oscPhase", "PHASE" } };
        for (int i = 0; i < 8; ++i)
            knob (r2[i][0], r2[i][1], 700 + i * 61, 224, 4);
    }

    //------------------------------------------------------------ rangee 2 : chaine soustractive
    static constexpr int chX = 8, chY = 308, chW = 744, chH = 208;

    juce::String choiceName (const juce::String& id) const
    {
        if (auto* cp = dynamic_cast<juce::AudioParameterChoice*> (apvts.getParameter (id)))
            return cp->getCurrentChoiceName();
        return {};
    }
    std::array<int, 4> chainOrder() const { return chainOrderFromIndex ((int) raw ("chainOrd")); }

    void moveSel (int dir)
    {
        auto o = chainOrder();
        int pos = 0;
        for (int i = 0; i < 4; ++i)
            if (o[(size_t) i] == selMod) pos = i;
        const int to = pos + dir;
        if (to < 0 || to > 3)
            return;
        std::swap (o[(size_t) pos], o[(size_t) to]);
        setParam ("chainOrd", (float) chainIndexFromOrder (o));
        refreshTexts();
    }

    void paintTile (juce::Graphics& g, juce::Rectangle<int> b, int pos)
    {
        const int m = chainOrder()[(size_t) pos];
        static const char* names[4] = { "FILTRE 1", "FILTRE 2", "MODULE 3", "MODULE 4" };
        juce::String what;
        bool off = false;
        if (m == 0)      what = choiceName ("filterType");
        else if (m == 1) { what = choiceName ("f2Type"); off = (int) raw ("f2Type") == 0; if (! off && raw ("f2Mode") > 0.5f) what += " //"; }
        else             { what = choiceName (mkids::type[m - 2]); off = (int) raw (mkids::type[m - 2]) == 0; }
        const bool sel = m == selMod;
        auto r = b.toFloat().reduced (1.0f);
        const auto col = Pal::role (m == 0 ? 1 : m == 1 ? 2 : m == 2 ? 3 : 5);
        g.setColour (col.withAlpha (sel ? 0.34f : 0.12f));
        g.fillRoundedRectangle (r, 5.0f);
        g.setColour (sel ? juce::Colours::white.withAlpha (0.9f) : col.withAlpha (0.7f));
        g.drawRoundedRectangle (r, 5.0f, sel ? 2.0f : 1.0f);
        g.setColour (off ? Pal::dim.withAlpha (0.55f) : Pal::text);
        g.setFont (Pal::mono (9.0f, true));
        g.drawText (juce::String (pos + 1) + "  " + names[m], b.getX() + 6, b.getY() + 4, b.getWidth() - 8, 12, juce::Justification::centredLeft);
        g.setFont (Pal::mono (10.5f, true));
        g.setColour (off ? Pal::dim.withAlpha (0.55f) : col.brighter (0.3f));
        g.drawText (what, b.getX() + 6, b.getY() + 18, b.getWidth() - 8, 14, juce::Justification::centredLeft);
        if (pos < 3)                      // fleche : le son passe d'un module au suivant
        {
            g.setColour (Pal::dim);
            g.setFont (Pal::mono (11.0f, true));
            g.drawText (">", b.getRight() - 1, b.getY() + 10, 8, 16, juce::Justification::centred);
        }
    }

    void buildChain()
    {
        panels.push_back ({ { chX, chY, chW, chH }, "SOUSTRACTIF   :   filtres et EQ  (clique un module ; < > change l'ordre, le son va de gauche a droite)", 1 });
        for (int pos = 0; pos < 4; ++pos)
        {
            auto* t = new ClickPanel();
            chainTiles.add (t);
            addAndMakeVisible (t);
            t->setBounds (16 + pos * 118, 332, 112, 38);
            t->onPaint = [this, pos] (juce::Graphics& g, juce::Rectangle<int> r) { paintTile (g, r, pos); };
            t->onClick = [this, pos] { selMod = chainOrder()[(size_t) pos]; refreshTexts(); updateVisibility(); };
        }
        button ("<", 494, 332, 26, 38, [this] { moveSel (-1); });
        button (">", 522, 332, 26, 38, [this] { moveSel (+1); });
        chainView = std::make_unique<ChainView> (proc);
        addAndMakeVisible (*chainView);
        chainView->setBounds (558, 332, 186, 104);

        // module 0 : filtre 1
        {
            auto& g0 = chainComps[0];
            g0.push_back (combo ("filterType", 16, 376, 170));
            const char* a[][2] = { { "cutoff", "COUPURE" }, { "resonance", "RESO" }, { "drive", "DRIVE" }, { "fltExtra", "FORME" }, { "fltEnvAmount", "ENV" }, { "fltKey", "CLAVIER" } };
            for (int i = 0; i < 6; ++i)
                g0.push_back (knob (a[i][0], a[i][1], 16 + i * 60, 402, 1));
            formKnob[0] = dynamic_cast<KnobComp*> (g0[4]);
        }
        // module 1 : filtre 2
        {
            auto& g1 = chainComps[1];
            g1.push_back (combo ("f2Type", 16, 376, 110));
            g1.push_back (combo ("f2Mode", 132, 376, 100));
            g1.push_back (combo ("f2EnvSel", 238, 376, 110));
            const char* b[][2] = { { "f2Cutoff", "COUPURE 2" }, { "f2Res", "RESO 2" }, { "f2Mix", "MIX 2" }, { "f2Vowel", "VOYELLE" }, { "f2EnvAmt", "ENV" }, { "f2Key", "CLAVIER" } };
            for (int i = 0; i < 6; ++i)
                g1.push_back (knob (b[i][0], b[i][1], 16 + i * 60, 402, 2));
        }
        // modules 3 et 4
        for (int k = 0; k < 2; ++k)
        {
            auto& gk = chainComps[2 + k];
            gk.push_back (combo (mkids::type[k], 16, 376, 150));
            gk.push_back (combo (mkids::envSel[k], 172, 376, 110));
            const char* ids[8] = { mkids::freq[k], mkids::res[k], mkids::mix[k], mkids::a[k], mkids::b[k], mkids::c[k], mkids::env[k], mkids::key[k] };
            const char* lb[8] = { "FREQ", "RESO", "MIX", "A", "B", "C", "ENV", "CLAVIER" };
            for (int i = 0; i < 8; ++i)
            {
                auto* kc = knob (ids[i], lb[i], 16 + i * 60, 402, 5);
                gk.push_back (kc);
                modKnob[k][i] = kc;
            }
        }
    }

    void buildVoice()
    {
        panels.push_back ({ { 756, chY, 436, chH }, "UNISON  /  VOIX  /  TIMBRE  /  VIE", 3 });
        combo ("uniMode", 764, 332, 150);
        auto* m = new juce::ToggleButton ("MONO");
        addAndMakeVisible (m);
        toggles.add (m);
        m->setBounds (924, 332, 80, 22);
        monoAtt = std::make_unique<APVTS::ButtonAttachment> (apvts, "mono", *m);
        const char* a[][2] = { { "detune", "DESACCORD" }, { "spread", "STEREO" }, { "uniBlend", "BLEND" }, { "glide", "GLIDE" }, { "unison", "VOIX" } };
        for (int i = 0; i < 5; ++i)
            knob (a[i][0], a[i][1], 762 + i * 62, 356, 3);
        const char* b[][2] = { { "tbAmt", "TIMBRE" }, { "tbDecay", "DUREE" }, { "tbEnd", "FIN" } };
        for (int i = 0; i < 3; ++i)
            knob (b[i][0], b[i][1], 762 + i * 62, 434, 3);
        for (int i = 0; i < 2; ++i)
        {
            auto* kc = knob (i == 0 ? "life" : "lifeExt", i == 0 ? "VIE" : "VIE +", 762 + (3 + i) * 62 + 14, 434, 4);
            kc->slider.textFromValueFunction = [] (double v) { return juce::String (juce::roundToInt (v * 100.0)) + " %"; };
            kc->slider.valueFromTextFunction = [] (const juce::String& t) { return (double) t.retainCharacters ("-0123456789.").getFloatValue() / 100.0; };
        }
    }


    void buildHeader()
    {
        prevBtn = button ("<", 330, 12, 30, 26, [this] { stepPreset (-1); });
        nextBtn = button (">", 700, 12, 30, 26, [this] { stepPreset (+1); });
        presetBtn = button ("", 364, 12, 332, 26, [this] { presetMenu(); });
        auto* ms = new juce::Slider (juce::Slider::LinearHorizontal, juce::Slider::NoTextBox);
        addAndMakeVisible (ms);
        masterSlider.reset (ms);
        ms->setBounds (820, 14, 160, 22);
        ms->setColour (juce::Slider::trackColourId, Pal::role (0));
        ms->setColour (juce::Slider::thumbColourId, Pal::role (0));
        masterAtt = std::make_unique<APVTS::SliderAttachment> (apvts, "master", *ms);
        const char* sz[] = { "P", "M", "G" };
        for (int i = 0; i < 3; ++i)
            button (sz[i], 990 + i * 28, 13, 26, 24, [this, i] { if (onSize) onSize (i == 0 ? 0.65f : i == 1 ? 0.85f : 1.0f); });
        combo ("quality", 1080, 13, 112);
        kbBtn = button ("CLAVIER", 738, 12, 76, 26, [this] { kbOn = ! kbOn; kbBtn->setToggleState (kbOn, juce::dontSendNotification); if (onKeyboard) onKeyboard (kbOn); });
    }

    //------------------------------------------------------------ rangee 3 : modulateurs
    static constexpr int rY = 522, MD = 62;          // MD : decalage des anciens onglets (SEQ, ROUTES, JEU) par rapport a leur position d'origine
    static constexpr int cy = rY + 110;              // haut du contenu des onglets

    juce::Slider* miniSlider (const juce::String& id, int x, int y, int w, int h, int role, std::vector<juce::Component*>* group)
    {
        auto* s = new juce::Slider (juce::Slider::LinearHorizontal, juce::Slider::NoTextBox);
        miniSliders.add (s);
        addAndMakeVisible (s);
        s->setBounds (x, y, w, h);
        s->setColour (juce::Slider::trackColourId, Pal::role (role));
        s->setColour (juce::Slider::thumbColourId, Pal::role (role));
        s->setPopupDisplayEnabled (true, true, nullptr);
        miniAtt.push_back (std::make_unique<APVTS::SliderAttachment> (apvts, id, *s));
        s->textFromValueFunction = [] (double v) { return juce::String (juce::roundToInt (v * 100.0)) + " %"; };
        s->valueFromTextFunction = [] (const juce::String& t) { return (double) t.retainCharacters ("-0123456789.").getFloatValue() / 100.0; };
        s->updateText();
        if (group != nullptr) group->push_back (s);
        return s;
    }

    // les 3 cibles directes + le dosage d'un modulateur m (0..3 LFO, 4..7 dessins) : x, y de depart, largeur totale
    void buildTargets (int m, int x, int y, int w, int role, std::vector<juce::Component*>& group)
    {
        const int sw = 56;
        auto* dc = combo (mdids::dose[m], x, y, w - sw - 4, &group);
        dc->setBounds (x, y, w - sw - 4, 20);
        miniSlider (mdids::doseAmt[m], x + w - sw, y, sw, 20, role, &group);
        for (int r = 0; r < 3; ++r)
        {
            auto* tc = combo (mdids::tg[m][r], x, y + 24 + r * 24, w - sw - 4, &group);
            tc->setBounds (x, y + 24 + r * 24, w - sw - 4, 20);
            miniSlider (mdids::am[m][r], x + w - sw, y + 24 + r * 24, sw, 20, role, &group);
        }
    }

    void buildModulators()
    {
        panels.push_back ({ { 8, rY, 752, 404 }, "MODULATEURS    (glisse une pastille sur un potard, ou choisis des cibles dans les cartes)", 0 });
        // pastilles de sources
        int i = 0;
        for (const auto& sd : kSources)
        {
            auto* pl = new SourcePill (sd.src, sd.name, Pal::role (sd.src == 9 || (sd.src >= 10 && sd.src <= 12) ? 4 : (sd.src == 1 || sd.src == 8 || sd.src == 14 || sd.src == 15) ? 0 : (sd.src == 2 || sd.src == 3 || sd.src == 13) ? 1 : sd.src == 18 ? 5 : 3));
            pills.add (pl);
            addAndMakeVisible (pl);
            const int row = i < 11 ? 0 : 1, col = i < 11 ? i : i - 11;
            pl->setBounds (16 + col * 67, rY + 54 + row * 28, 63, 24);
            ++i;
        }
        const char* tabs[] = { "ENVELOPPES", "LFO", "JEU", "SEQ", "ROUTES", "DESSIN" };
        for (int t = 0; t < 6; ++t)
            modTabBtn[t] = button (tabs[t], 16 + t * 92, rY + 24, 88, 22, [this, t] { setModTab (t); });

        // --- enveloppes : un cadre par enveloppe, avec ce qu'elle pilote ecrit dessous
        struct E { const char* a; const char* d; const char* s; const char* r; int role; };
        const E es[] = { { "attack", "decay", "sustain", "release", 0 },
                         { "fltAttack", "fltDecay", "fltSustain", "fltRelease", 1 },
                         { "modAttack", "modDecay", "modSustain", "modRelease", 2 } };
        for (int e = 0; e < 3; ++e)
        {
            const int x = 16 + e * 246;
            auto* v = new EnvView (proc, es[e].a, es[e].d, es[e].s, es[e].r, Pal::role (es[e].role));
            addAndMakeVisible (v);
            envViews.add (v);
            v->setBounds (x, cy + 18, 238, 60);
            modTabComps[0].push_back (v);
            const char* nm[] = { "A", "D", "S", "R" };
            const char* ids[] = { es[e].a, es[e].d, es[e].s, es[e].r };
            for (int k = 0; k < 4; ++k)
                modTabComps[0].push_back (knob (ids[k], nm[k], x + k * 59, cy + 80, es[e].role));
        }
        modTabComps[0].push_back (knob ("modAmount", "QTE MOD", 508, cy + 168, 2));

        // --- LFO : quatre cartes
        for (int l = 0; l < 4; ++l)
        {
            const int x = 16 + l * 184, w = 180;
            auto& tab = modTabComps[1];
            tab.push_back (combo (mdids::shape[l], x, cy + 16, w));
            tab.push_back (combo (mdids::sync[l], x, cy + 40, 98));
            lfoZoneCombo[l] = combo (mdids::zone[l], x + 102, cy + 40, 78);
            tab.push_back (lfoZoneCombo[l]);
            auto* lv = new LfoView (proc, mdids::shape[l], mdids::sync[l], mdids::rate[l], mdids::zone[l], mdids::inten[l], Pal::role (0));
            addAndMakeVisible (lv);
            lfoViews.add (lv);
            lv->setBounds (x, cy + 66, w, 38);
            tab.push_back (lv);
            lfoRateKnob[l] = knob (mdids::rate[l], "VITESSE", x, cy + 108, 0);
            tab.push_back (lfoRateKnob[l]);
            tab.push_back (knob (mdids::inten[l], "INTENSITE", x + 60, cy + 108, 0));
            tab.push_back (knob (mdids::fade[l], "MONTEE", x + 120, cy + 108, 0));
            buildTargets (l, x, cy + 198, w, 0, tab);
        }
        // --- jeu
        const char* mc[][2] = { { "macro1", "MACRO 1" }, { "macro2", "MACRO 2" }, { "macro3", "MACRO 3" }, { "macro4", "MACRO 4" },
                                { "velAmp", "VEL VOL" }, { "velFilter", "VEL FILTRE" }, { "ampKey", "NIV CLAVIER" }, { "bendRange", "BEND" } };
        for (int i2 = 0; i2 < 8; ++i2)
            modTabComps[2].push_back (knob (mc[i2][0], mc[i2][1], 16 + i2 * 80, 600 + MD, i2 < 4 ? 4 : 3));
    }

    //------------------------------------------------------------ effets et master
    void buildFx()
    {
        panels.push_back ({ { 764, rY, 428, 214 }, "EFFETS", 5 });
        const char* tabs[] = { "DISTO", "RACK", "CHORUS", "DELAY", "REVERB", "PHASER" };
        for (int t = 0; t < 6; ++t)
            fxTabBtn[t] = button (tabs[t], 772 + t * 70, rY + 24, 66, 22, [this, t] { setFxTab (t); });
        const int fy = rY + 52;

        // DISTO : distorsion de chaque voix (apres la chaine soustractive)
        fxTabComps[0].push_back (combo ("distType", 772, fy, 160));
        fxTabComps[0].push_back (knob ("distAmt", "QUANTITE", 772, fy + 28, 5));
        fxTabComps[0].push_back (knob ("distMix", "MIX", 836, fy + 28, 5));

        // RACK : 4 emplacements d'effets, un seul affiche a la fois
        for (int s = 0; s < 4; ++s)
        {
            rackBtn[s] = button ("", 772 + s * 104, fy, 100, 22, [this, s] { selSlot = s; refreshTexts(); updateVisibility(); });
            fxTabComps[1].push_back (rackBtn[s]);
            const juce::String n = "fx" + juce::String (s + 1);
            rackComps[s].push_back (combo (n + "Type", 772, fy + 26, 160));
            auto* on = new juce::ToggleButton ("ACTIF");
            addAndMakeVisible (on);
            toggles.add (on);
            on->setBounds (940, fy + 26, 80, 22);
            rackOnAtt.push_back (std::make_unique<APVTS::ButtonAttachment> (apvts, n + "On", *on));
            rackComps[s].push_back (on);
            const char* ks[5] = { "Mix", "A", "B", "C", "D" };
            for (int k = 0; k < 5; ++k)
            {
                auto* kc = knob (n + ks[k], k == 0 ? "MIX" : ks[k], 772 + k * 66, fy + 52, 5);
                rackComps[s].push_back (kc);
                rackKnob[s][k] = kc;
            }
        }

        struct F { const char* id; const char* l; };
        const std::vector<F> fx[4] = {
            { { "chorusMix", "MIX" }, { "chorusRate", "VITESSE" }, { "chorusDepth", "PROFOND." }, { "chorusDelay", "DELAI" }, { "chorusFeedback", "FEEDBACK" } },
            { { "delayMix", "MIX" }, { "delayTime", "TEMPS" }, { "delayFeedback", "FEEDBACK" }, { "delayLP", "AIGU" }, { "delayHP", "GRAVE" } },
            { { "reverbMix", "MIX" }, { "reverbSize", "TAILLE" }, { "reverbDamp", "AMORTI" }, { "reverbPre", "PRE-DELAY" }, { "reverbLP", "AIGU" }, { "reverbHP", "GRAVE" } },
            { { "phaserMix", "MIX" }, { "phaserRate", "VITESSE" }, { "phaserDepth", "PROFOND." }, { "phaserFeedback", "FEEDBACK" }, { "phaserCentre", "CENTRE" } } };
        for (int t = 0; t < 4; ++t)
        {
            auto& tab = fxTabComps[2 + t];
            if (t == 1)
            {
                tab.push_back (combo ("delaySync", 772, fy, 100));
                tab.push_back (combo ("delayMode", 880, fy, 120));
            }
            int i = 0;
            for (const auto& f : fx[t])
            {
                tab.push_back (knob (f.id, f.l, 772 + (i % 6) * 66, fy + 28, 5));
                ++i;
            }
        }

        // MASTER : compresseur, limiteur, EQ final
        panels.push_back ({ { 764, rY + 220, 428, 184 }, "MASTER  /  SORTIE", 3 });
        const char* mtabs[] = { "COMPRESSEUR", "LIMITEUR  LARGEUR", "EQ FINAL" };
        const int mx[] = { 772, 888, 1048 }, mw[] = { 112, 156, 96 };
        for (int t = 0; t < 3; ++t)
            masterTabBtn[t] = button (mtabs[t], mx[t], rY + 244, mw[t], 22, [this, t] { masterTab = t; refreshTexts(); updateVisibility(); });
        const int my = rY + 272;
        {
            const char* c[][2] = { { "compThresh", "SEUIL" }, { "compRatio", "RATIO" }, { "compAttack", "ATTAQUE" }, { "compRelease", "RELEASE" }, { "compMakeup", "MAKEUP" }, { "compMix", "MIX" } };
            for (int i = 0; i < 6; ++i)
                masterTabComps[0].push_back (knob (c[i][0], c[i][1], 772 + i * 66, my, 3));
            const char* l[][2] = { { "limCeil", "PLAFOND" }, { "limRel", "RELEASE" }, { "clipAmt", "ANTI-ECR." }, { "width", "LARGEUR" } };
            for (int i = 0; i < 4; ++i)
                masterTabComps[1].push_back (knob (l[i][0], l[i][1], 772 + i * 66, my, 3));
        }
        // EQ final : graphique + reglages de la bande choisie
        eqGraph = std::make_unique<EqGraph> (proc);
        addAndMakeVisible (*eqGraph);
        eqGraph->setBounds (772, my - 2, 208, 100);
        eqGraph->onSelect = [this] (int b) { selBand = b; refreshTexts(); updateVisibility(); };
        masterTabComps[2].push_back (eqGraph.get());
        for (int b = 0; b < 8; ++b)
        {
            auto* bb = button (juce::String (b + 1), 772 + b * 26, my + 102, 24, 20, [this, b] { selBand = b; eqGraph->sel = b; refreshTexts(); updateVisibility(); });
            eqBtn[b] = bb;
            masterTabComps[2].push_back (bb);
            const juce::String n = "eq" + juce::String (b + 1);
            eqComps[b].push_back (knob (n + "Freq", "FREQ", 990, my - 2, 3));
            eqComps[b].push_back (knob (n + "Gain", "GAIN", 1050, my - 2, 3));
            eqComps[b].push_back (knob (n + "Q", "Q", 1110, my - 2, 3));
            eqComps[b].push_back (combo (n + "Type", 990, my + 78, 110, nullptr));
            auto* on = new juce::ToggleButton ("ACTIF");
            addAndMakeVisible (on);
            toggles.add (on);
            on->setBounds (1108, my + 78, 76, 22);
            eqOnAtt.push_back (std::make_unique<APVTS::ButtonAttachment> (apvts, n + "On", *on));
            eqComps[b].push_back (on);
        }
        masterTabComps[2].push_back (miniSlider ("eqOut", 990, my + 104, 130, 18, 3, nullptr));
        eqOutSlider = miniSliders.getLast();
        eqOutSlider->textFromValueFunction = [] (double v) { return juce::String (v, 1) + " dB"; };
        eqOutSlider->valueFromTextFunction = [] (const juce::String& t) { return (double) t.getFloatValue(); };
        eqOutSlider->updateText();
    }

    void setModTab (int t) { curModTab = t; updateVisibility(); }
    void setFxTab (int t)  { curFxTab = t; updateVisibility(); }

    // Affiche ce qui doit l'etre : onglet courant, module choisi dans la chaine, dessin choisi, emplacement du rack, bande d'EQ
    void updateVisibility()
    {
        for (int i = 0; i < 6; ++i)
        {
            for (auto* c : modTabComps[i]) c->setVisible (i == curModTab);
            modTabBtn[i]->setToggleState (i == curModTab, juce::dontSendNotification);
        }
        for (int d = 0; d < 4; ++d)
            for (auto* c : dessinComps[d])
                c->setVisible (curModTab == 5 && d == selDessin);
        for (int d = 0; d < 4; ++d)
            dessinBtn[d]->setToggleState (d == selDessin, juce::dontSendNotification);
        for (int m = 0; m < 4; ++m)
            for (auto* c : chainComps[m]) c->setVisible (m == selMod);
        for (int i = 0; i < 6; ++i)
        {
            for (auto* c : fxTabComps[i]) c->setVisible (i == curFxTab);
            fxTabBtn[i]->setToggleState (i == curFxTab, juce::dontSendNotification);
        }
        for (int s = 0; s < 4; ++s)
        {
            for (auto* c : rackComps[s]) c->setVisible (curFxTab == 1 && s == selSlot);
            rackBtn[s]->setToggleState (s == selSlot, juce::dontSendNotification);
        }
        for (int t = 0; t < 3; ++t)
        {
            for (auto* c : masterTabComps[t]) c->setVisible (t == masterTab);
            masterTabBtn[t]->setToggleState (t == masterTab, juce::dontSendNotification);
        }
        for (int b = 0; b < 8; ++b)
        {
            for (auto* c : eqComps[b]) c->setVisible (masterTab == 2 && b == selBand);
            eqBtn[b]->setToggleState (b == selBand, juce::dontSendNotification);
        }
        if (eqGraph != nullptr) eqGraph->sel = selBand;
        repaint();
    }

    //------------------------------------------------------------ sequenceur
    void buildSeq()
    {
        auto& tab = modTabComps[3];
        auto addBtn = [&] (const juce::String& text, int x, int y, int w, int h, std::function<void()> fn)
        {
            auto* b = button (text, x, y, w, h, std::move (fn));
            tab.push_back (b);
            return b;
        };

        // ligne A : transport, tempo, vitesse, longueur, duree de note, motifs
        playBtn = addBtn ("PLAY", 16, 580 + MD, 46, 24, {});
        playBtn->setClickingTogglesState (true);
        playBtn->setColour (juce::TextButton::buttonOnColourId, Pal::role (0));
        playAtt = std::make_unique<APVTS::ButtonAttachment> (apvts, "seqOn", *playBtn);
        recBtn = addBtn ("REC", 66, 580 + MD, 40, 24, {});
        recBtn->setClickingTogglesState (true);
        recBtn->setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffd0314a));
        recAtt = std::make_unique<APVTS::ButtonAttachment> (apvts, "seqRec", *recBtn);

        tempoSlider.reset (new juce::Slider (juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight));
        tempoSlider->setTextBoxStyle (juce::Slider::TextBoxRight, false, 44, 22);
        addAndMakeVisible (*tempoSlider);
        tempoSlider->setBounds (112, 580 + MD, 138, 24);
        tempoAtt = std::make_unique<APVTS::SliderAttachment> (apvts, "seqTempo", *tempoSlider);
        tab.push_back (tempoSlider.get());
        tab.push_back (combo ("seqRate", 256, 581 + MD, 62));
        tab.push_back (combo ("seqBars", 322, 581 + MD, 96));
        gateSlider.reset (new juce::Slider (juce::Slider::LinearHorizontal, juce::Slider::NoTextBox));
        addAndMakeVisible (*gateSlider);
        gateSlider->setBounds (424, 580 + MD, 84, 24);
        gateSlider->setPopupDisplayEnabled (true, true, nullptr);
        gateAtt = std::make_unique<APVTS::SliderAttachment> (apvts, "seqGate", *gateSlider);
        tab.push_back (gateSlider.get());
        for (int i = 0; i < 8; ++i)
        {
            auto* b = addBtn (juce::String (i + 1), 520 + i * 28, 580 + MD, 26, 24, [this, i] { proc.sequencer.selectPattern (i); refreshTexts(); });
            patBtn[i] = b;
        }

        // ligne B : voies, outils, pages
        const char* lanes[] = { "NOTE", "VELO", "DUREE", "PROBA", "GLISSE", "MOD" };
        for (int i = 0; i < 6; ++i)
            laneBtn[i] = addBtn (lanes[i], 16 + i * 54, 610 + MD, 52, 22, [this, i] { stepGrid->lane = i; refreshTexts(); });
        addBtn ("ALEA", 344, 610 + MD, 50, 22, [this] { randomizeLane(); });
        addBtn ("VIDER", 396, 610 + MD, 50, 22, [this] { clearLane(); });
        addBtn ("<", 448, 610 + MD, 28, 22, [this] { proc.sequencer.rotate (-1, seqLength()); });
        addBtn (">", 478, 610 + MD, 28, 22, [this] { proc.sequencer.rotate (+1, seqLength()); });
        addBtn ("COPIE", 510, 610 + MD, 50, 22, [this] { clip = proc.sequencer.snapshot(); hasClip = true; });
        addBtn ("COLLE", 562, 610 + MD, 50, 22, [this] { if (hasClip) proc.sequencer.load (clip); });
        for (int i = 0; i < 4; ++i)
            pageBtn[i] = addBtn ("M" + juce::String (i + 1), 618 + i * 33, 610 + MD, 32, 22, [this, i] { stepGrid->page = i; refreshTexts(); });

        stepGrid = std::make_unique<SeqGrid> (proc);
        addAndMakeVisible (*stepGrid);
        stepGrid->setBounds (16, 638 + MD, 704, 128);
        tab.push_back (stepGrid.get());
    }

    //------------------------------------------------------------ onglet ROUTES : les 12 branchements, editables
    void buildRoutes()
    {
        auto& tab = modTabComps[4];
        const int colW = 356, rowH = 29, y0 = 592 + MD;
        for (int s = 1; s <= numSlots; ++s)
        {
            const juce::String n = "mx" + juce::String (s);
            const int col = (s - 1) / 6, row = (s - 1) % 6;
            const int x = 16 + col * (colW + 8), y = y0 + row * rowH;
            auto* cs = combo (n + "Src", x, y, 80);
            auto* cd = combo (n + "Dst", x + 84, y, 134);
            tab.push_back (cs);
            tab.push_back (cd);

            auto* sl = new juce::Slider (juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
            sl->setTextBoxStyle (juce::Slider::TextBoxRight, false, 38, 22);
            sl->setBounds (x + 222, y, 108, 22);
            addAndMakeVisible (sl);
            routeSliders.push_back (std::unique_ptr<juce::Slider> (sl));
            routeAmtAtt.push_back (std::make_unique<APVTS::SliderAttachment> (apvts, n + "Amt", *sl));
            sl->textFromValueFunction = [] (double v) { return juce::String (juce::roundToInt (v * 100.0)) + "%"; };
            sl->valueFromTextFunction = [] (const juce::String& t) { return (double) t.retainCharacters ("-0123456789.").getFloatValue() / 100.0; };
            sl->updateText();
            tab.push_back (sl);

            tab.push_back (button ("x", x + 334, y, 22, 22, [this, n]
            {
                setParam (n + "Amt", 0.0f);
                setParam (n + "Src", 0.0f);
                setParam (n + "Dst", 0.0f);
                repaint();
            }));

            // une source et une cible choisies dans la liste : si la quantite est a zero, on la met a 50 % pour que ca s'entende
            auto fill = [this, n]
            {
                if ((int) raw (n + "Src") > 0 && (int) raw (n + "Dst") > 0 && std::abs (raw (n + "Amt")) < 0.001f)
                    setParam (n + "Amt", 0.5f);
            };
            cs->onChange = fill;
            cd->onChange = fill;
        }
    }

    //------------------------------------------------------------ onglet DESSIN : 4 courbes dessinees, chacune avec sa carte
    void buildDraw()
    {
        auto& tab = modTabComps[5];
        for (int d = 0; d < 4; ++d)
        {
            dessinBtn[d] = button ("DESSIN " + juce::String (d + 1), 16 + d * 104, cy + 14, 100, 22, [this, d] { selDessin = d; refreshTexts(); updateVisibility(); });
            tab.push_back (dessinBtn[d]);
            auto& g = dessinComps[d];
            auto* dv = new DrawLfoView (proc, d);
            addAndMakeVisible (dv);
            drawViews.add (dv);
            dv->setBounds (16, cy + 42, 430, 150);
            g.push_back (dv);
            const char* names[5] = { "RAMPE", "SINUS", "ALEA", "ESCALIER", "PLAT" };
            for (int i = 0; i < 5; ++i)
                g.push_back (button (names[i], 16 + i * 86, cy + 198, 82, 22, [dv, i] { dv->setShape (i); }));
            const int rx = 462;
            g.push_back (combo (mdids::sync[4 + d], rx, cy + 42, 150));
            drawRateKnob[d] = knob (mdids::rate[4 + d], "VITESSE", rx, cy + 68, 3);
            g.push_back (drawRateKnob[d]);
            g.push_back (knob (mdids::smooth[d], "LISSAGE", rx + 62, cy + 68, 3));
            g.push_back (knob (mdids::steps[d], "PAS", rx + 124, cy + 68, 3));
            g.push_back (knob (mdids::inten[4 + d], "INTENSITE", rx + 186, cy + 68, 3));
            buildTargets (4 + d, rx, cy + 158, 290, 3, g);
        }
    }

    int seqLength() const { return juce::jlimit (1, StepSequencerData::maxBars, (int) raw ("seqBars") + 1) * 16; }

    void randomizeLane()
    {
        auto& sq = proc.sequencer;
        juce::Random rng;
        const int len = seqLength(), lane = stepGrid->lane;
        static const int scale[] = { 0, 3, 5, 7, 10, 12 };
        const int root = juce::jlimit (36, 60, sq.get (StepSequencerData::laneNote, 0));
        for (int i = 0; i < len; ++i)
        {
            switch (lane)
            {
                case StepSequencerData::laneNote:
                    sq.on[(size_t) i] = rng.nextInt (100) < 55;
                    sq.set (lane, i, root + scale[rng.nextInt (6)] + (rng.nextInt (5) == 0 ? 12 : 0));
                    break;
                case StepSequencerData::laneVel:   sq.set (lane, i, 60 + rng.nextInt (68)); break;
                case StepSequencerData::laneLen:   sq.set (lane, i, 20 + rng.nextInt (81)); break;
                case StepSequencerData::laneProb:  { static const int p[] = { 100, 100, 75, 50 }; sq.set (lane, i, p[rng.nextInt (4)]); break; }
                case StepSequencerData::laneSlide: sq.set (lane, i, rng.nextInt (100) < 20 ? 1 : 0); break;
                default:                           sq.set (lane, i, rng.nextInt (101)); break;
            }
        }
        ++sq.revision;
    }

    void clearLane()
    {
        auto& sq = proc.sequencer;
        const int lane = stepGrid->lane;
        for (int i = 0; i < StepSequencerData::maxSteps; ++i)
        {
            if (lane == StepSequencerData::laneNote)
                sq.on[(size_t) i] = false;
            else
                sq.set (lane, i, StepSequencerData::laneDefault (lane));
        }
        ++sq.revision;
    }

    //------------------------------------------------------------ textes explicatifs (ce que pilote quoi)
    static juce::String pct (float v) { return (v >= 0.0f ? "+" : "") + juce::String (juce::roundToInt (v * 100.0f)) + " %"; }

    // lignes « qui pilote quoi » pour une enveloppe : 1 = ENV FILTRE, 2 = ENV MOD
    juce::StringArray envTargets (int env) const
    {
        juce::StringArray out;
        const bool isFlt = env == 1;
        const int sel = isFlt ? 0 : 1;
        if (isFlt && std::abs (raw ("fltEnvAmount")) > 0.005f) out.add ("FILTRE 1  coupure  " + pct (raw ("fltEnvAmount")));
        if (! isFlt && std::abs (raw ("modAmount")) > 0.005f) out.add ("OSC A  position  " + pct (raw ("modAmount")));
        if ((int) raw ("f2Type") > 0 && (int) raw ("f2EnvSel") == sel && std::abs (raw ("f2EnvAmt")) > 0.005f) out.add ("FILTRE 2  coupure  " + pct (raw ("f2EnvAmt")));
        for (int k = 0; k < 2; ++k)
            if ((int) raw (mkids::type[k]) > 0 && (int) raw (mkids::envSel[k]) == sel && std::abs (raw (mkids::env[k])) > 0.005f)
                out.add ("MODULE " + juce::String (k + 3) + "  coupure  " + pct (raw (mkids::env[k])));
        const auto tn = MonSyntheProcessor::modTargetNames();
        for (int s = 1; s <= numSlots; ++s)
        {
            const juce::String n = "mx" + juce::String (s);
            if ((int) raw (n + "Src") == (isFlt ? 3 : 2) && (int) raw (n + "Dst") > 0 && std::abs (raw (n + "Amt")) > 0.005f)
                out.add ("route : " + tn[juce::jlimit (0, tn.size() - 1, (int) raw (n + "Dst"))].replace ("  ", " ") + "  " + pct (raw (n + "Amt")));
        }
        return out;
    }

    void paintEnvTexts (juce::Graphics& g)
    {
        static const char* titles[3] = { "ENV VOLUME", "ENV FILTRE", "ENV MOD" };
        static const char* notes[3] = { "pilote : le volume de chaque note", "pilote :", "pilote :" };
        for (int e = 0; e < 3; ++e)
        {
            const int x = 16 + e * 246;
            g.setColour (Pal::role (e));
            g.setFont (Pal::mono (11.0f, true));
            g.drawText (titles[e], x, cy, 238, 16, juce::Justification::centredLeft);
            g.setColour (Pal::dim);
            g.setFont (Pal::mono (9.0f));
            g.drawText (notes[e], x, cy + 164, 238, 12, juce::Justification::centredLeft);
            if (e > 0)
            {
                const auto lines = envTargets (e);
                g.setColour (Pal::text.withAlpha (0.9f));
                g.setFont (Pal::mono (9.5f, true));
                const int maxW = e == 2 ? 170 : 238, x0 = e == 2 ? x + 64 : x;
                if (lines.isEmpty())
                {
                    g.setColour (Pal::dim);
                    g.drawText ("rien pour l'instant", x0, cy + 178, maxW, 12, juce::Justification::centredLeft);
                }
                for (int i = 0; i < juce::jmin (6, lines.size()); ++i)
                    g.drawText (lines[i], x0, cy + 178 + i * 13, maxW, 12, juce::Justification::centredLeft);
            }
        }
    }

    void paintChainTexts (juce::Graphics& g)
    {
        g.setColour (Pal::dim);
        g.setFont (Pal::mono (9.0f));
        juce::String l1, l2, l3;
        if (selMod == 0)
        {
            l1 = "FILTRE 1 : coupure pilotee par ENV FILTRE (reglage ENV), clavier (CLAVIER) et velocite (VEL FILTRE).";
            l2 = "DRIVE : sature le son a l'entree de la chaine, avant tous les modules.";
            l3 = "FORME : seulement MS-20 (passe-haut d'entree) et SEM (passe-bas > coupe-bande > passe-haut).";
        }
        else if (selMod == 1)
        {
            l1 = "FILTRE 2 : choisis l'enveloppe qui le pilote (ENV FILTRE ou ENV MOD) puis sa quantite (ENV).";
            l2 = "SERIE : il filtre ce qui sort du module d'avant. PARALLELE : il filtre l'entree du module d'avant,";
            l3 = "puis les deux sorties se melangent (MIX 2).";
        }
        else
        {
            const int k = selMod - 2, t = (int) raw (mkids::type[k]);
            l1 = "MODULE " + juce::String (selMod + 1) + " : choisis l'enveloppe qui le pilote (ENV FILTRE ou ENV MOD) puis sa quantite (ENV).";
            if (t == 1)       { l2 = "EQ 3 BANDES : GRAVE et AIGU (plateaux) et MILIEU a la frequence FREQ ; LARGEUR = finesse du milieu."; l3 = "Au centre, une bande ne change rien ; vers la droite elle monte, vers la gauche elle baisse (15 dB)."; }
            else if (t == 2)  { l2 = "COUPE-BANDE : enleve une zone autour de FREQ ; LARGEUR regle l'etroitesse."; }
            else if (t >= 3 && t <= 6) { l2 = "Passe-haut / passe-bas a 12 ou 24 dB par octave ; RESO ajoute un pic a la coupure."; }
            else if (t == 7)  { l2 = "MS-20 : filtre agressif ; PH ENTREE = passe-haut place avant ; DRIVE le fait mordre."; }
            else if (t == 8)  { l2 = "SEM : FORME passe en douceur de passe-bas a coupe-bande puis passe-haut."; }
            else if (t == 9)  { l2 = "OTA : passe-bas a 4 poles qui grogne quand la resonance monte ; DRIVE le charge."; }
            else if (t == 10) { l2 = "NOTCH AIGU : creux tres etroit (le trou autour de 12 kHz de certaines machines)."; }
            else              { l2 = "Choisis un type pour activer ce module."; }
        }
        g.drawText (l1, 16, chY + 176, 540, 11, juce::Justification::centredLeft);
        g.drawText (l2, 16, chY + 186, 540, 11, juce::Justification::centredLeft);
        if (l3.isNotEmpty())
            g.drawText (l3, 16, chY + 196, 540, 11, juce::Justification::centredLeft);
        g.setFont (Pal::mono (8.5f));
        g.drawText ("COURBE de toute la chaine (approchee)", 558, chY + 132, 186, 11, juce::Justification::centredLeft);
        g.drawText ("DRIVE et disto s'ajoutent hors courbe", 558, chY + 144, 186, 11, juce::Justification::centredLeft);
    }

    void paintFxTexts (juce::Graphics& g)
    {
        g.setColour (Pal::dim);
        g.setFont (Pal::mono (8.5f));
        if (curFxTab == 0)
            g.drawFittedText ("DISTORSION DE CHAQUE VOIX, apres la chaine soustractive.\n\nSOFT et ASYM : chaleur.  HARD : sec.  FOLD : repli d'onde.\nCRUSH : bits.  CHEBYSHEV : harmoniques 3 et 5.\nDOUX>DUR : de la saturation douce a l'ecretage franc quand la QUANTITE monte.",
                              910, rY + 78, 276, 130, juce::Justification::topLeft, 9);
        if (curFxTab == 1)
            g.drawText ("4 effets en serie, avant le compresseur. Choisis un emplacement.", 772, rY + 190, 410, 12, juce::Justification::centredLeft);
        if (masterTab == 1)
            g.drawFittedText ("PLAFOND : niveau max du limiteur.\nRELEASE : vitesse de remontee.\nANTI-ECR. : coupe doucement les pointes avant le limiteur (0 = coupe).\nLARGEUR : 100 % = normal.",
                              1040, rY + 280, 146, 100, juce::Justification::topLeft, 9);
        if (masterTab == 2)
        {
            g.drawText ("SORTIE EQ", 1126, rY + 376, 60, 10, juce::Justification::centredLeft);
            g.drawText ("clic : choisir / glisser : freq + gain / double-clic : on-off / molette : Q", 772, rY + 396, 410, 10, juce::Justification::centredLeft);
        }
    }

    //------------------------------------------------------------ clavier a l'ecran
    void buildKeyboard()
    {
        keyboard = std::make_unique<juce::MidiKeyboardComponent> (proc.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard);
        keyboard->setAvailableRange (36, 96);
        keyboard->setKeyWidth (24.0f);
        keyboard->setLowestVisibleKey (36);
        keyboard->setWantsKeyboardFocus (true);
        keyboard->setColour (juce::MidiKeyboardComponent::whiteNoteColourId, Pal::text.withMultipliedBrightness (0.85f));
        keyboard->setColour (juce::MidiKeyboardComponent::blackNoteColourId, Pal::bg.darker (0.4f));
        keyboard->setColour (juce::MidiKeyboardComponent::keySeparatorLineColourId, Pal::line);
        keyboard->setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, Pal::role (0).withAlpha (0.85f));
        keyboard->setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, Pal::role (0).withAlpha (0.25f));
        keyboard->setBounds (8, H + 4, W - 16, KB - 8);
        addChildComponent (*keyboard);
    }

    void setKeyboardShown (bool shown)
    {
        keyboard->setVisible (shown);
        if (shown)
            keyboard->grabKeyboardFocus();
    }

    //------------------------------------------------------------ presets
    void stepPreset (int d)
    {
        const int n = MonSyntheProcessor::getNumFactoryPresets();
        if (n <= 0) return;
        presetIdx = (presetIdx + d + n) % n;
        proc.loadFactoryPreset (presetIdx);
        refreshTexts();
    }
    void presetMenu()
    {
        juce::PopupMenu menu;
        juce::StringArray cats;
        for (int i = 0; i < MonSyntheProcessor::getNumFactoryPresets(); ++i)
            cats.addIfNotAlreadyThere (MonSyntheProcessor::getFactoryPresetCategory (i));
        for (const auto& c : cats)
        {
            juce::PopupMenu sub;
            for (int i = 0; i < MonSyntheProcessor::getNumFactoryPresets(); ++i)
                if (MonSyntheProcessor::getFactoryPresetCategory (i) == c)
                    sub.addItem (1 + i, MonSyntheProcessor::getFactoryPresetName (i), true, i == presetIdx);
            menu.addSubMenu (c, sub);
        }
        juce::Component::SafePointer<Content> safe (this);
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (presetBtn), [safe] (int r)
        {
            if (safe != nullptr && r > 0) { safe->presetIdx = r - 1; safe->proc.loadFactoryPreset (r - 1); safe->refreshTexts(); }
        });
    }

    void refreshTexts()
    {
        const auto names = WavetableBank::tableNames();
        for (int i = 0; i < tableButtons.size(); ++i)
        {
            const int ti = juce::jlimit (0, names.size() - 1, (int) raw (tableBtnForB[(size_t) i] ? "tableB" : "tableA"));
            tableButtons[i]->setButtonText (ti >= WavetableBank::numTables
                                                ? "FICHIER " + juce::String (ti - WavetableBank::numTables + 1) + " : " + proc.getUserTableName (ti - WavetableBank::numTables)
                                                : names[ti]);
        }
        if (stepGrid != nullptr)
        {
            for (int i = 0; i < 6; ++i) laneBtn[i]->setToggleState (stepGrid->lane == i, juce::dontSendNotification);
            for (int i = 0; i < 4; ++i) pageBtn[i]->setToggleState (stepGrid->page == i, juce::dontSendNotification);
            for (int i = 0; i < 8; ++i) patBtn[i]->setToggleState (proc.sequencer.currentPattern() == i, juce::dontSendNotification);
        }
        {
            for (int l = 0; l < 4; ++l)
                if (lfoRateKnob[l] != nullptr)
                {
                    const bool synced = (int) raw (mdids::sync[l]) > 0;
                    lfoRateKnob[l]->label.setText (synced ? "SYNCHRO" : "VITESSE", juce::dontSendNotification);
                    lfoRateKnob[l]->slider.setEnabled (! synced);
                    lfoRateKnob[l]->setAlpha (synced ? 0.4f : 1.0f);
                    lfoZoneCombo[l]->setEnabled (! synced);
                    lfoZoneCombo[l]->setAlpha (synced ? 0.4f : 1.0f);
                }
            for (int d = 0; d < 4; ++d)
                if (drawRateKnob[d] != nullptr)
                {
                    const bool synced = (int) raw (mdids::sync[4 + d]) > 0;
                    drawRateKnob[d]->label.setText (synced ? "SYNCHRO" : "VITESSE", juce::dontSendNotification);
                    drawRateKnob[d]->slider.setEnabled (! synced);
                    drawRateKnob[d]->setAlpha (synced ? 0.4f : 1.0f);
                }
            if (modTabBtn[4] != nullptr)
                modTabBtn[4]->setButtonText ("ROUTES " + juce::String (usedRoutes()) + "/" + juce::String (numSlots));

            // filtre 1 : FORME n'a de sens que pour MS-20 (12) et SEM (13)
            if (formKnob[0] != nullptr)
            {
                const int ft = (int) raw ("filterType");
                const bool on = ft == 12 || ft == 13;
                formKnob[0]->label.setText (ft == 12 ? "PH ENTREE" : "FORME", juce::dontSendNotification);
                formKnob[0]->slider.setEnabled (on);
                formKnob[0]->setAlpha (on ? 1.0f : 0.3f);
            }
            // modules 3 et 4 : sens des reglages selon le type
            for (int k = 0; k < 2; ++k)
            {
                const int t = (int) raw (mkids::type[k]);
                struct L { const char* f; const char* r; const char* a; const char* b; const char* c; };
                static const L ls[11] = {
                    { "FREQ", "RESO", "A", "B", "C" },
                    { "FREQ MIL.", "LARGEUR", "GRAVE", "MILIEU", "AIGU" },
                    { "FREQ", "LARGEUR", "", "", "" },
                    { "COUPURE", "RESO", "", "", "" }, { "COUPURE", "RESO", "", "", "" },
                    { "COUPURE", "RESO", "", "", "" }, { "COUPURE", "RESO", "", "", "" },
                    { "COUPURE", "RESO", "PH ENTREE", "DRIVE", "" },
                    { "COUPURE", "RESO", "FORME", "DRIVE", "" },
                    { "COUPURE", "RESO", "", "DRIVE", "" },
                    { "FREQ", "ETROIT", "", "", "" } };
                const auto& L0 = ls[juce::jlimit (0, 10, t)];
                const char* txt[5] = { L0.f, L0.r, "MIX", nullptr, nullptr };
                (void) txt;
                const char* abc[3] = { L0.a, L0.b, L0.c };
                modKnob[k][0]->label.setText (L0.f, juce::dontSendNotification);
                modKnob[k][1]->label.setText (L0.r, juce::dontSendNotification);
                for (int i = 0; i < 3; ++i)
                {
                    auto* kc = modKnob[k][3 + i];
                    const bool used = abc[i][0] != 0 && t > 0;
                    kc->label.setText (used ? abc[i] : "-", juce::dontSendNotification);
                    kc->slider.setEnabled (used);
                    kc->setAlpha (used ? 1.0f : 0.25f);
                }
                for (int i : { 0, 1, 2, 6, 7 })
                {
                    modKnob[k][i]->slider.setEnabled (t > 0);
                    modKnob[k][i]->setAlpha (t > 0 ? 1.0f : 0.35f);
                }
            }
            // rack : noms des 4 reglages selon le type
            for (int sl = 0; sl < 4; ++sl)
            {
                const int t = (int) raw ("fx" + juce::String (sl + 1) + "Type");
                rackBtn[sl]->setButtonText (juce::String (sl + 1) + "  " + FxRack::typeNames()[juce::jlimit (0, FxRack::typeNames().size() - 1, t)]);
                for (int k = 0; k < 4; ++k)
                {
                    auto* kc = rackKnob[sl][k + 1];
                    const auto lab = t > 0 ? FxRack::label (t, k) : juce::String();
                    kc->label.setText (lab.isNotEmpty() ? lab.toUpperCase() : juce::String ("-"), juce::dontSendNotification);
                    kc->slider.setEnabled (t > 0);
                    kc->setAlpha (t > 0 ? 1.0f : 0.3f);
                    const int slot = sl, knobIdx = k;
                    kc->slider.textFromValueFunction = [this, slot, knobIdx] (double v)
                    {
                        const int ty = (int) raw ("fx" + juce::String (slot + 1) + "Type");
                        return ty > 0 ? FxRack::valueText (ty, knobIdx, (float) v) : juce::String (v, 2);
                    };
                }
                rackKnob[sl][0]->slider.setEnabled (t > 0);
                rackKnob[sl][0]->setAlpha (t > 0 ? 1.0f : 0.3f);
            }
            // tuiles de la chaine : on les repeint (type, ordre)
            for (auto* t : chainTiles) t->repaint();
            if (eqGraph != nullptr) eqGraph->repaint();
            if (chainView != nullptr) chainView->repaint();
            for (int b = 0; b < 8; ++b)
                if (eqBtn[b] != nullptr)
                    eqBtn[b]->setColour (juce::TextButton::textColourOffId, raw ("eq" + juce::String (b + 1) + "On") > 0.5f ? Pal::role (0) : Pal::dim);
        }
        const int n = MonSyntheProcessor::getNumFactoryPresets();
        presetBtn->setButtonText (n > 0 ? MonSyntheProcessor::getFactoryPresetName (juce::jlimit (0, n - 1, presetIdx)) : juce::String ("---"));
        repaint();
    }

    //------------------------------------------------------------ dessin
    void paint (juce::Graphics& g) override
    {
        g.fillAll (Pal::bg);
        g.setColour (Pal::text);
        g.setFont (Pal::mono (30.0f, true));
        g.drawText ("MS1", 16, 6, 120, 38, juce::Justification::centredLeft);
        g.setFont (Pal::mono (10.0f));
        g.setColour (Pal::dim);
        g.drawText ("ANKS Labs", 16, 34, 120, 12, juce::Justification::centredLeft);
        g.drawText ("VOLUME", 820, 2, 160, 12, juce::Justification::centredLeft);
        for (const auto& p : panels)
        {
            g.setColour (Pal::panel);
            g.fillRoundedRectangle (p.r.toFloat(), 6.0f);
            g.setColour (Pal::role (p.role).withAlpha (0.55f));
            g.drawRoundedRectangle (p.r.toFloat().reduced (0.5f), 6.0f, 1.0f);
            g.setColour (Pal::role (p.role));
            g.setFont (Pal::mono (11.0f, true));
            g.drawText (p.title, p.r.getX() + 10, p.r.getY() + 4, p.r.getWidth() - 20, 16, juce::Justification::centredLeft);
        }
        if (curModTab == 0)
            paintEnvTexts (g);
        if (curModTab == 1)
        {
            for (int l = 0; l < 4; ++l)
            {
                g.setColour (Pal::role (0));
                g.setFont (Pal::mono (11.0f, true));
                g.drawText ("LFO " + juce::String (l + 1), 16 + l * 184, cy, 180, 16, juce::Justification::centredLeft);
                g.setColour (Pal::dim);
                g.setFont (Pal::mono (8.0f));
                g.drawText ("DOSAGE  /  3 CIBLES", 16 + l * 184, cy + 187, 120, 10, juce::Justification::centredLeft);
            }
        }
        if (curModTab == 5)
        {
            g.setColour (Pal::dim);
            g.setFont (Pal::mono (8.5f));
            g.drawText ("DOSAGE  /  3 CIBLES", 462, cy + 148, 200, 10, juce::Justification::centredLeft);
            g.drawFittedText ("Dessine la courbe a la souris ; clic droit = remet a zero.   PAS : nombre de marches (2 a 32).   LISSAGE : 0 = escalier, 1 = rampe.\n"
                              "Choisis a droite ce que ce dessin pilote (3 cibles) ; INTENSITE regle sa hauteur. Les 4 dessins tournent chacun a leur vitesse.",
                              16, cy + 226, 430, 44, juce::Justification::topLeft, 3);
            g.setColour (Pal::dim);
        }
        if (curModTab == 4)
        {
            g.setColour (Pal::dim);
            g.setFont (Pal::mono (8.5f));
            for (int col = 0; col < 2; ++col)
            {
                const int x = 16 + col * 364;
                g.drawText ("SOURCE", x, 578 + MD, 80, 11, juce::Justification::centredLeft);
                g.drawText ("CIBLE", x + 84, 578 + MD, 134, 11, juce::Justification::centredLeft);
                g.drawText ("QUANTITE", x + 222, 578 + MD, 108, 11, juce::Justification::centredLeft);
            }
        }
        paintChainTexts (g);
        paintFxTexts (g);
        if (modMsg.isNotEmpty() && juce::Time::getMillisecondCounter() < modMsgUntil)
        {
            g.setColour (modMsgOk ? juce::Colour (0xff3ddc97) : juce::Colour (0xffd0314a));
            g.setFont (Pal::mono (9.5f, true));
            g.drawText (modMsg, 330, rY + 3, 424, 14, juce::Justification::centredRight);
        }
        if (curModTab == 3)
        {
            g.setColour (Pal::dim);
            g.setFont (Pal::mono (8.5f));
            g.drawText ("TEMPO", 112, 568 + MD, 100, 11, juce::Justification::centredLeft);
            g.drawText ("PAS", 256, 568 + MD, 62, 11, juce::Justification::centredLeft);
            g.drawText ("LONGUEUR", 322, 568 + MD, 96, 11, juce::Justification::centredLeft);
            g.drawText ("DUREE NOTE", 424, 568 + MD, 90, 11, juce::Justification::centredLeft);
            g.drawText ("MOTIF", 520, 568 + MD, 90, 11, juce::Justification::centredLeft);
        }
    }

    void paintOverChildren (juce::Graphics& g) override
    {
        // valeur ecrite sur les petits curseurs de quantite (cartes des modulateurs)
        g.setFont (Pal::mono (8.0f, true));
        for (auto* ms : miniSliders)
        {
            if (! ms->isVisible() || ms == eqOutSlider)
                continue;
            const int v = juce::roundToInt ((float) ms->getValue() * 100.0f);
            g.setColour (v == 0 ? Pal::dim.withAlpha (0.8f) : Pal::text);
            g.drawText ((v > 0 ? "+" : "") + juce::String (v), ms->getBounds().withHeight (9).translated (0, -1), juce::Justification::centredRight);
        }
        for (auto* k : knobs)
        {
            if (! k->isVisible() || k->target == 0)
                continue;
            float total = 0.0f;
            for (int s = 1; s <= numSlots; ++s)
            {
                const juce::String n = "mx" + juce::String (s);
                if ((int) raw (n + "Src") > 0 && (int) raw (n + "Dst") == k->target)
                    total += raw (n + "Amt");
            }
            if (std::abs (total) < 0.001f)
                continue;
            auto& sl = k->slider;
            const auto b = sl.getBounds().toFloat() + k->getPosition().toFloat();
            const float rad = juce::jmin (b.getWidth(), b.getHeight()) * 0.5f - 1.0f;
            const float a0 = juce::MathConstants<float>::pi * 1.2f, a1 = juce::MathConstants<float>::pi * 2.8f;
            const float pos = (float) sl.valueToProportionOfLength (sl.getValue());
            const float from = a0 + (a1 - a0) * pos;
            const float to = a0 + (a1 - a0) * juce::jlimit (0.0f, 1.0f, pos + total * 0.5f);
            juce::Path p;
            p.addCentredArc (b.getCentreX(), b.getCentreY(), rad, rad, 0.0f, juce::jmin (from, to), juce::jmax (from, to), true);
            g.setColour (juce::Colours::white.withAlpha (0.9f));
            g.strokePath (p, juce::PathStrokeType (2.6f));
        }
    }

    //------------------------------------------------------------ membres
    MonSyntheProcessor& proc;
    APVTS& apvts;
    std::vector<Panel> panels;
    juce::OwnedArray<KnobComp> knobs;
    juce::OwnedArray<juce::ComboBox> combos;
    juce::OwnedArray<juce::TextButton> buttons;
    juce::OwnedArray<juce::ToggleButton> toggles;
    juce::OwnedArray<SourcePill> pills;
    juce::OwnedArray<WaveView> waves;
    juce::OwnedArray<EnvView> envViews;
    juce::OwnedArray<LfoView> lfoViews;
    juce::OwnedArray<DrawLfoView> drawViews;
    KnobComp* drawRateKnob[4] {};
    KnobComp* formKnob[1] {};
    KnobComp* modKnob[2][8] {};
    KnobComp* rackKnob[4][5] {};
    juce::ComboBox* lfoZoneCombo[4] {};
    juce::OwnedArray<ClickPanel> chainTiles;
    std::unique_ptr<ChainView> chainView;
    std::unique_ptr<EqGraph> eqGraph;
    juce::OwnedArray<juce::Slider> miniSliders;
    std::vector<std::unique_ptr<APVTS::SliderAttachment>> miniAtt;
    std::vector<std::unique_ptr<APVTS::ButtonAttachment>> rackOnAtt, eqOnAtt;
    juce::Slider* eqOutSlider = nullptr;
    std::vector<juce::Component*> chainComps[4], dessinComps[4], rackComps[4], masterTabComps[3], eqComps[8];
    juce::TextButton* dessinBtn[4] {};
    juce::TextButton* rackBtn[4] {};
    juce::TextButton* masterTabBtn[3] {};
    juce::TextButton* eqBtn[8] {};
    int selMod = 0, selDessin = 0, selSlot = 0, masterTab = 0, selBand = 0;
    std::unique_ptr<juce::FileChooser> chooser;
    bool modMsgOk = false;
    std::vector<std::unique_ptr<juce::Slider>> routeSliders;
    std::vector<std::unique_ptr<APVTS::SliderAttachment>> routeAmtAtt;
    juce::String modMsg;
    juce::uint32 modMsgUntil = 0;
    KnobComp* lfoRateKnob[4] {};
    juce::Array<juce::TextButton*> tableButtons;
    std::vector<bool> tableBtnForB;
    std::vector<std::unique_ptr<APVTS::ComboBoxAttachment>> comboAtt;
    std::unique_ptr<APVTS::ButtonAttachment> monoAtt;
    std::unique_ptr<juce::Slider> masterSlider;                     // le curseur AVANT son attachement : l'attachement se detache d'un curseur encore vivant
    std::unique_ptr<APVTS::SliderAttachment> masterAtt;
    juce::TextButton *prevBtn = nullptr, *nextBtn = nullptr, *presetBtn = nullptr;
    juce::TextButton* modTabBtn[6] {};
    juce::TextButton* fxTabBtn[6] {};
    std::vector<juce::Component*> modTabComps[6], fxTabComps[6];
    int curModTab = 0, curFxTab = 0, presetIdx = 0;
    std::function<void (float)> onSize;
    std::function<void (bool)> onKeyboard;
    static constexpr int KB = 72;
    juce::TextButton *playBtn = nullptr, *recBtn = nullptr, *patBtn[8] {}, *laneBtn[6] {}, *pageBtn[4] {}, *kbBtn = nullptr;
    std::unique_ptr<APVTS::ButtonAttachment> playAtt, recAtt;
    std::unique_ptr<juce::Slider> tempoSlider, gateSlider;
    std::unique_ptr<APVTS::SliderAttachment> tempoAtt, gateAtt;
    std::unique_ptr<SeqGrid> stepGrid;
    std::unique_ptr<juce::MidiKeyboardComponent> keyboard;
    StepSequencerData::PatData clip;
    bool hasClip = false, kbOn = false;
};

//==============================================================================
MS0Editor::MS0Editor (MonSyntheProcessor& p) : juce::AudioProcessorEditor (p), proc (p)
{
    Pal::update (0.52f);
    laf.refreshColours();
    setLookAndFeel (&laf);
    content = std::make_unique<Content> (p);
    content->setLookAndFeel (&laf);
    addAndMakeVisible (*content);
    content->refreshTexts();
    const juce::File sizeFile = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory).getChildFile ("ANKS Labs/MS1size.txt");
    float s0 = 0.65f;
    if (sizeFile.existsAsFile())
        s0 = juce::jlimit (0.4f, 1.6f, sizeFile.loadFileAsString().getFloatValue());
    content->onSize = [this, sizeFile] (float s)
    {
        sizeFile.getParentDirectory().createDirectory();
        sizeFile.replaceWithText (juce::String (s));
        setSize ((int) (W * s), (int) (contentH() * s));
    };
    content->onKeyboard = [this] (bool shown)
    {
        kbShown = shown;
        content->setKeyboardShown (shown);
        getConstrainer()->setFixedAspectRatio ((double) W / (double) contentH());
        setSize (getWidth(), (int) std::lround ((double) getWidth() * contentH() / W));
    };
    kbShown = proc.wrapperType == juce::AudioProcessor::wrapperType_Standalone;      // sans hote : le clavier est affiche d'office
    content->kbOn = kbShown;
    content->kbBtn->setToggleState (kbShown, juce::dontSendNotification);
    content->setKeyboardShown (kbShown);
    setResizable (true, true);
    setResizeLimits (W * 2 / 5, (H + 72) * 2 / 5, W * 2, (H + 72) * 2);
    getConstrainer()->setFixedAspectRatio ((double) W / (double) contentH());
    setSize ((int) (W * s0), (int) (contentH() * s0));
    startTimerHz (15);
}

MS0Editor::~MS0Editor()
{
    stopTimer();
    content->setLookAndFeel (nullptr);
    setLookAndFeel (nullptr);
}

void MS0Editor::paint (juce::Graphics& g) { g.fillAll (Pal::bg); }

void MS0Editor::resized()
{
    content->setBounds (0, 0, W, contentH());
    content->setTransform (juce::AffineTransform::scale ((float) getWidth() / (float) W));
}

bool MS0Editor::isInterestedInFileDrag (const juce::StringArray& files)
{
    for (const auto& f : files)
    {
        const auto ext = juce::File (f).getFileExtension().toLowerCase();
        if (ext == ".wav" || ext == ".aif" || ext == ".aiff" || ext == ".flac")
            return true;
    }
    return false;
}

void MS0Editor::filesDropped (const juce::StringArray& files, int x, int)
{
    if (files.isEmpty())
        return;
    const float ux = (float) x / ((float) getWidth() / (float) W);      // x dans le repere 1200 px de l'interface
    const bool forB = ux >= 352.0f && ux < 692.0f;                     // depose sur l'oscillateur B -> FICHIER 2 ; ailleurs -> FICHIER 1 sur A
    content->loadUserFile (forB ? 1 : 0, juce::File (files[0]), forB ? "tableB" : "tableA");
}

void MS0Editor::timerCallback()
{
    content->refreshTexts();
}

void MS0Editor::showTabForSnapshot (int modTab, int fxTab, int masterTab, int selMod, int selDessin, int selSlot)
{
    content->masterTab = masterTab;
    content->selMod = selMod;
    content->selDessin = selDessin;
    content->selSlot = selSlot;
    content->setModTab (modTab);
    content->setFxTab (fxTab);
}

void MS0Editor::snapshotSetup (bool keyboard, int seqLane)
{
    kbShown = keyboard;
    content->kbOn = keyboard;
    content->kbBtn->setToggleState (keyboard, juce::dontSendNotification);
    content->setKeyboardShown (keyboard);
    content->stepGrid->lane = seqLane;
    setSize (W, contentH());
}
