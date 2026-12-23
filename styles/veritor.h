#ifndef VERITOR_H
#define VERITOR_H

#ifdef CONFIG_STYLES

// ============================================================================
// 1. Default Palette & Runtime Color Args (Edit Mode / Bluetooth)
//    - BASE_COLOR_ARG -> main_color   (default: OrangeRed)
//    - ALT_COLOR_ARG  -> accent_color (default: DarkOrange)
// ============================================================================
using VeritorDefaultMain = OrangeRed;    // Rgb<255, 14, 0>  - primary blade core
using VeritorDefaultAccent = DarkOrange; // Rgb<255, 68, 0>  - pommel & dimmed rest glow
using VeritorDefaultPulseColor = Rgb<255, 45, 0>;
using VeritorBlastColor = Amber;            // Rgb<255, 135, 0> - blaster deflection spot
using VeritorClashColor = Rgb<255, 215, 0>; // Gold             - clash & lockup bind point
using VeritorSwingColor = Amber;            // Rgb<255, 191, 0> - swing shimmer
using VeritorMeltColor = Rgb<255, 235, 0>;  // Amber-Gold       - tip melt shift
using VeritorDragColor = Yellow;            // Rgb<255, 255, 0> - tip drag sparks
using VeritorOffColor = Rgb<0, 0, 0>;       // Black (required for Mix<> compatibility)

template <class DEFAULT_MAIN = VeritorDefaultMain>
using VeritorMainColorT = RgbArg<BASE_COLOR_ARG, DEFAULT_MAIN>;

template <class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorAccentColorT = RgbArg<ALT_COLOR_ARG, DEFAULT_ACCENT>;

// ============================================================================
// 2. Ignited Core & Truth Pulse
// ============================================================================
template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_PULSE = VeritorDefaultPulseColor>
using VeritorIgnitedCoreT = Pulsing<
    VeritorMainColorT<DEFAULT_MAIN>,
    DEFAULT_PULSE,
    2200>;
// Truth Pulse wave (~3/4" white band: 400ms base hold -> 750ms up -> 750ms down)
using VeritorTruthPulseWave = TrConcat<
    TrInstant,
    AlphaL<White, Bump<Int<0>, Int<700>>>, TrDelay<400>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<0>>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<32768>>,
    TrFade<150>>;

using VeritorBladeInOut = InOutTrL<TrWipe<200>, TrWipeIn<250>, Black>;

// Fires Truth Pulse 750ms after ignition (synced with pston.wav)
using VeritorIgnitionPulse = TransitionEffectL<
    TrConcat<TrInstant, AlphaL<Black, Int<0>>, TrDelay<750>, VeritorTruthPulseWave>,
    EFFECT_IGNITION>;

// ============================================================================
// 3. Combat & Utility Layers
// ============================================================================
using VeritorBlast = TransitionEffectL<
    TrConcat<
        TrInstant,
        Layers<
            AlphaL<
                Mix<Int<21000>, AlphaL<Black, Int<0>>, Black>,
                Scale<Bump<Scale<BladeAngle<>, Int<28000>, Int<8000>>, Int<6000>>, Int<32768>, Int<0>>>,
            AlphaL<
                VeritorBlastColor,
                Bump<Scale<BladeAngle<>, Int<28000>, Int<8000>>, Int<6000>>>>,
        TrFade<250>>,
    EFFECT_BLAST>;

using VeritorClash = ResponsiveClashL<
    VeritorClashColor,
    TrInstant, TrFade<200>,
    Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>,
    Int<6000>, Int<20000>>;

using VeritorLockup = LockupTrL<
    Layers<
        AlphaL<
            AudioFlickerL<VeritorClashColor>,
            Bump<
                Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>,
                Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>,
        AlphaL<
            VeritorBlastColor,
            Bump<
                Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>,
                Int<10000>>>>,
    TrConcat<TrInstant, VeritorClashColor, TrFade<300>>,
    TrConcat<TrJoinR<TrWipe<100>, TrWipeIn<100>>, VeritorClashColor, TrJoinR<TrWipe<100>, TrWipeIn<100>>>,
    SaberBase::LOCKUP_NORMAL>;

using VeritorSwing = AlphaL<
    AudioFlickerL<VeritorSwingColor>,
    Scale<IsLessThan<SwingSpeed<600>, Int<13600>>, Scale<SwingSpeed<600>, Int<-19300>, Int<32768>>, Int<0>>>;

using VeritorDrag = LockupTrL<
    AlphaL<BrownNoiseFlickerL<VeritorDragColor, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>,
    TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>;

template <class DEFAULT_MAIN = VeritorDefaultMain>
using VeritorMeltT = LockupTrL<
    AlphaL<Mix<TwistAngle<>, VeritorMainColorT<DEFAULT_MAIN>, VeritorMeltColor>, SmoothStep<Int<28000>, Int<5000>>>,
    TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>;

using VeritorBatteryLevel = TransitionEffectL<
    TrConcat<
        TrInstant,
        AlphaL<Mix<BatteryLevel, Red, Green>, SmoothStep<BatteryLevel, Int<-10>>>,
        TrDelay<2500>, TrFade<500>>,
    EFFECT_BATTERY_LEVEL>;

// ============================================================================
// 4. Main Blade (Standalone SubBlade — No Mask Needed)
// ============================================================================
template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_PULSE = VeritorDefaultPulseColor>
using VeritorMainBladeT = Layers<
    VeritorIgnitedCoreT<DEFAULT_MAIN, DEFAULT_PULSE>,
    VeritorSwing,
    VeritorBlast,
    VeritorClash,
    VeritorLockup,
    VeritorDrag,
    VeritorMeltT<DEFAULT_MAIN>,
    VeritorIgnitionPulse,
    TransitionEffectL<VeritorTruthPulseWave, EFFECT_FORCE>,
    TransitionEffectL<TrDoEffect<TrInstant, EFFECT_FORCE>, EFFECT_USER3>,
    TransitionEffectL<TrDoEffect<TrInstant, EFFECT_FORCE>, EFFECT_USER4>,
    VeritorBladeInOut,
    VeritorBatteryLevel>;

using VeritorMainBlade = VeritorMainBladeT<>;

// Display mode main blade: dark with 1-hour auto-off
using VeritorMainDisplay = Layers<
    VeritorOffColor,
    TransitionEffectL<
        TrConcat<TrDelayX<Int<3600000>>, TrDoEffect<TrInstant, EFFECT_FAST_OFF>>,
        EFFECT_IGNITION>,
    InOutTrL<TrInstant, TrFade<250>, VeritorOffColor>>;

// ============================================================================
// 5. Crystal Chamber (Standalone SubBlade — No Mask Needed)
// ============================================================================
#ifdef HILT_HAS_CRYSTAL_CHAMBER

template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorChamberRestT = Pulsing<
    Mix<Int<4000>, Black, VeritorAccentColorT<DEFAULT_ACCENT>>,
    Mix<Int<18000>, Black, VeritorMainColorT<DEFAULT_MAIN>>,
    3000>;

template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_PULSE = VeritorDefaultPulseColor>
using VeritorCrystalPulseAnimT = TrConcat<
    TrInstant, White, TrDelay<400>,
    VeritorIgnitedCoreT<DEFAULT_MAIN, DEFAULT_PULSE>, TrDelay<1500>,
    TrInstant>;

template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_ACCENT = VeritorDefaultAccent,
          class DEFAULT_PULSE = VeritorDefaultPulseColor>
using VeritorCrystalChamberT = Layers<
    White,
    TransitionEffectL<
        TrConcat<TrInstant, VeritorIgnitedCoreT<DEFAULT_MAIN, DEFAULT_PULSE>, TrDelay<750>,
                 VeritorCrystalPulseAnimT<DEFAULT_MAIN, DEFAULT_PULSE>>,
        EFFECT_IGNITION>,
    TransitionEffectL<VeritorCrystalPulseAnimT<DEFAULT_MAIN, DEFAULT_PULSE>, EFFECT_FORCE>,
    InOutTrL<TrInstant, TrFade<250>, VeritorChamberRestT<DEFAULT_MAIN, DEFAULT_ACCENT>>,
    TransitionEffectL<
        TrConcat<TrInstant, VeritorIgnitedCoreT<DEFAULT_MAIN, DEFAULT_PULSE>, TrDelayX<WavLen<EFFECT_PREON>>, TrInstant>,
        EFFECT_PREON>>;

template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorCrystalDisplayT = Layers<
    VeritorChamberRestT<DEFAULT_MAIN, DEFAULT_ACCENT>,
    InOutTrL<TrInstant, TrFade<250>, VeritorChamberRestT<DEFAULT_MAIN, DEFAULT_ACCENT>>>;

using VeritorCrystalChamber = VeritorCrystalChamberT<>;
using VeritorCrystalDisplay = VeritorCrystalDisplayT<>;

#endif // HILT_HAS_CRYSTAL_CHAMBER

// ============================================================================
// 6. Pommel (Standalone SubBlade)
// ============================================================================
#ifdef HILT_HAS_POMMEL

template <class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorPommelIdleT = Mix<Int<8000>, Black, VeritorAccentColorT<DEFAULT_ACCENT>>;

template <class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorPommelActiveT = AudioFlicker<
    VeritorAccentColorT<DEFAULT_ACCENT>,
    Mix<Int<20000>, Black, VeritorAccentColorT<DEFAULT_ACCENT>>>;

template <class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorPommelT = Layers<
    VeritorPommelActiveT<DEFAULT_ACCENT>,
    InOutTrL<TrInstant, TrWipeIn<250>, VeritorPommelIdleT<DEFAULT_ACCENT>>>;

template <class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorPommelDisplayT = Layers<
    VeritorOffColor,
    InOutTrL<TrInstant, TrWipeIn<250>, VeritorPommelIdleT<DEFAULT_ACCENT>>>;

using VeritorPommel = VeritorPommelT<>;
using VeritorPommelDisplay = VeritorPommelDisplayT<>;

#endif // HILT_HAS_POMMEL

// ============================================================================
// 7. Variable-Blade Preset Macros
//    Expands blades in order: Main -> Crystal (if defined) -> Pommel (if defined)
// ============================================================================
#ifdef HILT_HAS_CRYSTAL_CHAMBER
#define VERITOR_CRYSTAL_SLOT(main_c, accent_c, pulse_c) \
    StylePtr<VeritorCrystalChamberT<main_c, accent_c, pulse_c>>(),
#define VERITOR_CRYSTAL_DISPLAY_SLOT(main_c, accent_c) StylePtr<VeritorCrystalDisplayT<main_c, accent_c>>(),
#else
#define VERITOR_CRYSTAL_SLOT(main_c, accent_c, pulse_c)
#define VERITOR_CRYSTAL_DISPLAY_SLOT(main_c, accent_c)
#endif

#ifdef HILT_HAS_POMMEL
#define VERITOR_POMMEL_SLOT(accent_c) StylePtr<VeritorPommelT<accent_c>>(),
#define VERITOR_POMMEL_DISPLAY_SLOT(accent_c) StylePtr<VeritorPommelDisplayT<accent_c>>(),
#else
#define VERITOR_POMMEL_SLOT(accent_c)
#define VERITOR_POMMEL_DISPLAY_SLOT(accent_c)
#endif
#define VERITOR_PRESET_COLOR_PULSE(font, track, name, main_color, accent_color, pulse_color) \
    {font, track,                                                                            \
     StylePtr<VeritorMainBladeT<main_color, pulse_color>>(),                                 \
     VERITOR_CRYSTAL_SLOT(main_color, accent_color, pulse_color)                             \
         VERITOR_POMMEL_SLOT(accent_color)                                                   \
             name}

#define VERITOR_DISPLAY_PRESET_COLOR(font, track, name, main_color, accent_color) \
    {font, track,                                                                 \
     StylePtr<VeritorMainDisplay>(),                                              \
     VERITOR_CRYSTAL_DISPLAY_SLOT(main_color, accent_color)                       \
         VERITOR_POMMEL_DISPLAY_SLOT(accent_color)                                \
             name}
#define VERITOR_PRESET_COLOR(font, track, name, main_color, accent_color) \
    VERITOR_PRESET_COLOR_PULSE(font, track, name, main_color, accent_color, VeritorDefaultPulseColor)
#define VERITOR_PRESET(font, track, name) \
    VERITOR_PRESET_COLOR(font, track, name, VeritorDefaultMain, VeritorDefaultAccent)

#define VERITOR_DISPLAY_PRESET(font, track, name) \
    VERITOR_DISPLAY_PRESET_COLOR(font, track, name, VeritorDefaultMain, VeritorDefaultAccent)

#endif // CONFIG_STYLES
#endif // VERITOR_H