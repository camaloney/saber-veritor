#ifndef VERITOR_H
#define VERITOR_H

/*
 * ============================================================================
 * CHARACTER PROFILE: VERITOR ("VER-ih-tor")
 * Source of Truth: Veritor — Character Profile, Creed & Gear (V3) (2026-12-27)
 * Blade Style Authority: veritor.h (ProffieOS 8.10 / Proffieboard v3.9)
 * ============================================================================
 *
 * 1. IDENTITY & ALIGNMENT
 *    - Name / Title: A Veritor (formerly Caelen Vane, Jedi archivist).
 *    - Alignment: True Grey (unaligned). Walks the threshold between light
 *      and dark; treats the Force as an ambient current rather than dogma.
 *    - Origin Arc: Discovered the Jedi Council concealed the Sith's survival
 *      and unaffiliated Force users; walked away to seek truth. Later
 *      uncovered a Sith Holocron first (rejected its path as equally flawed),
 *      then recovered a Great Holocron (Father of Mortis equilibrium).
 *
 * 2. PHILOSOPHY & COMBAT DOCTRINE
 *    - The "Fishnet" Principle: Laminar flow / zero-wake presence. Moves
 *      through the Force like water through a net—no friction or disturbance.
 *    - Fighting Style: Form II (Makashi) integrated with Trakata (non-linear
 *      ignition/de-ignition feints, switchless gesture ignition).
 *    - Lethality: Strictly pragmatic; avoids conflict, ends unavoidable fights
 *      swiftly by targeting limbs/weapon with zero concept of dueling honor.
 *
 * 3. SIGNATURE FORCE MECHANICS
 *    - Zero-Passive-Augmentation (unenhanced baseline until impact/evasion)
 *    - Null Anchor & Ambient Force Density Modulation
 *    - Somatic Micro-Reading, Shatterpoint, Harmonic Dissonance (lie detection)
 *    - Inert-Matter Micro-TK (precision only; no heavy telekinesis)
 *    - Harmonic Blade Disguise: Drives the "Truth Pulse" white wave beacon
 *      and locks the exposed kyber crystal to solid White post-ignition.
 *    - Kyber Echo Extraction & cross-holocron coupling (Great/Jedi/Sith + Wayfinder).
 *
 * 4. AUTHORITATIVE BLADE & CHASSIS SPEC (veritor.h)
 *    - BASE_COLOR_ARG (Main):   OrangeRed  -> Rgb<255, 14, 0>
 *    - ALT_COLOR_ARG  (Accent): DarkOrange -> Rgb<255, 68, 0>
 *    - Pulse Core:              Rgb<255, 45, 0> (2200ms cycle)
 *    - Blast / Swing:           Amber (Rgb<255, 135, 0> / Rgb<255, 191, 0>)
 *    - Clash / Lockup:          Gold  (Rgb<255, 215, 0>)
 *    - Melt / Drag:             Amber-Gold (Rgb<255, 235, 0>) / Yellow (Rgb<255, 255, 0>)
 *    - Crystal Chamber (Off):   Pulsing dim DarkOrange/OrangeRed (3000ms loop)
 *    - Crystal Chamber (On):    Solid White after ignition choreography
 *    - Truth Pulse Wave:        ~3/4" White band (400ms hold -> 750ms up ->
 *                               750ms down -> 150ms fade). Auto-fires 750ms
 *                               post-ignition (synced to pston.wav); manual
 *                               trigger via EFFECT_FORCE, EFFECT_USER3, EFFECT_USER4.
 *    - Display Mode:            Dark main blade, 1-hour auto-off (3600000 ms).
 *    - Target Hardware:         89Sabers Starkiller (bladePin 128px / blade2Pin 18px).
 * ============================================================================
 */

#ifdef CONFIG_STYLES

// ============================================================================
// 1. Default Palette & Runtime Color Args (Edit Mode / Bluetooth)
//    - BASE_COLOR_ARG -> main_color   (default: OrangeRed)
//    - ALT_COLOR_ARG  -> accent_color (default: DarkOrange)
// ============================================================================
using VeritorDefaultMain = OrangeRed;             // Rgb<255, 14, 0>  - primary blade core
using VeritorDefaultAccent = DarkOrange;          // Rgb<255, 68, 0>  - pommel & dimmed rest glow
using VeritorDefaultPulseColor = Rgb<255, 45, 0>; // Core pulse shift (2200ms cycle)
using VeritorBlastColor = Amber;                  // Rgb<255, 135, 0> - blaster deflection spot
using VeritorClashColor = Rgb<255, 215, 0>;       // Gold             - clash & lockup bind point
using VeritorSwingColor = Amber;                  // Rgb<255, 191, 0> - swing shimmer
using VeritorMeltColor = Rgb<255, 235, 0>;        // Amber-Gold       - tip melt shift
using VeritorDragColor = Yellow;                  // Rgb<255, 255, 0> - tip drag sparks
using VeritorOffColor = Rgb<0, 0, 0>;             // Black (required for Mix<> compatibility)

// Runtime-editable color argument wrappers (ProffieOS Edit Mode / WebUSB / BLE)
template <class DEFAULT_MAIN = VeritorDefaultMain>
using VeritorMainColorT = RgbArg<BASE_COLOR_ARG, DEFAULT_MAIN>;

template <class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorAccentColorT = RgbArg<ALT_COLOR_ARG, DEFAULT_ACCENT>;

// ============================================================================
// 2. Ignited Core & Truth Pulse
// ============================================================================
// Subtle breathing orange core; reflects Veritor's controlled laminar equilibrium
template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_PULSE = VeritorDefaultPulseColor>
using VeritorIgnitedCoreT = Pulsing<
    VeritorMainColorT<DEFAULT_MAIN>,
    DEFAULT_PULSE,
    2200>;

// Truth Pulse wave (~3/4" white band: 400ms base hold -> 750ms up -> 750ms down -> 150ms fade)
// Lore: Harmonic Blade Disguise beacon drawing opponent focus toward the weapon.
using VeritorTruthPulseWave = TrConcat<
    TrInstant,
    AlphaL<White, Bump<Int<0>, Int<700>>>, TrDelay<400>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<0>>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<32768>>,
    TrFade<150>>;

// Crisp Makashi/Trakata-friendly ignition (200ms out) and retraction (250ms in)
using VeritorBladeInOut = InOutTrL<TrWipe<200>, TrWipeIn<250>, Black>;

// Fires Truth Pulse automatically 750ms after ignition (synced with pston.wav)
using VeritorIgnitionPulse = TransitionEffectL<
    TrConcat<TrInstant, AlphaL<Black, Int<0>>, TrDelay<750>, VeritorTruthPulseWave>,
    EFFECT_IGNITION>;

// ============================================================================
// 3. Combat & Utility Layers
// ============================================================================
// Responsive blaster deflection: dark scorch ring + Amber impact flash angled to blade position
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

// Angle-responsive Gold clash flash (200ms fade)
using VeritorClash = ResponsiveClashL<
    VeritorClashColor,
    TrInstant, TrFade<200>,
    Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>,
    Int<6000>, Int<20000>>;

// Dual-layer lockup bind point: AudioFlicker Gold core + Amber flare scaled by swing speed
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

// Motion-reactive Amber swing shimmer (fades in smoothly above SwingSpeed threshold)
using VeritorSwing = AlphaL<
    AudioFlickerL<VeritorSwingColor>,
    Scale<IsLessThan<SwingSpeed<600>, Int<13600>>, Scale<SwingSpeed<600>, Int<-19300>, Int<32768>>, Int<0>>>;

// Ground/wall tip drag: crackling Yellow BrownNoiseFlicker at the blade tip
using VeritorDrag = LockupTrL<
    AlphaL<BrownNoiseFlickerL<VeritorDragColor, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>,
    TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>;

// Twist-angle tip melt: shifts smoothly from main core color to Amber-Gold
template <class DEFAULT_MAIN = VeritorDefaultMain>
using VeritorMeltT = LockupTrL<
    AlphaL<Mix<TwistAngle<>, VeritorMainColorT<DEFAULT_MAIN>, VeritorMeltColor>, SmoothStep<Int<28000>, Int<5000>>>,
    TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>;

// On-demand battery gauge (Red = low, Green = full; holds 2500ms then fades 500ms)
using VeritorBatteryLevel = TransitionEffectL<
    TrConcat<
        TrInstant,
        AlphaL<Mix<BatteryLevel, Red, Green>, SmoothStep<BatteryLevel, Int<-10>>>,
        TrDelay<2500>, TrFade<500>>,
    EFFECT_BATTERY_LEVEL>;

// ============================================================================
// 4. Main Blade (Standalone SubBlade — No Mask Needed)
//    Truth Pulse triggers: auto @ 750ms post-ignition, EFFECT_FORCE,
//    EFFECT_USER3, and EFFECT_USER4.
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

// Display mode main blade: dark with 1-hour auto-off (3600000 ms) to preserve battery
using VeritorMainDisplay = Layers<
    VeritorOffColor,
    TransitionEffectL<
        TrConcat<TrDelayX<Int<3600000>>, TrDoEffect<TrInstant, EFFECT_FAST_OFF>>,
        EFFECT_IGNITION>,
    InOutTrL<TrInstant, TrFade<250>, VeritorOffColor>>;

// ============================================================================
// 5. Crystal Chamber (Standalone SubBlade — No Mask Needed)
//    - Resting/Off: pulsing dim DarkOrange & OrangeRed (3000ms loop)
//    - Ignited:     locks solid White after ignition choreography
// ============================================================================
#ifdef HILT_HAS_CRYSTAL_CHAMBER

template <class DEFAULT_MAIN = VeritorDefaultMain,
          class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorChamberRestT = Pulsing<
    Mix<Int<4000>, Black, VeritorAccentColorT<DEFAULT_ACCENT>>,
    Mix<Int<18000>, Black, VeritorMainColorT<DEFAULT_MAIN>>,
    3000>;

// Crystal chamber pulse choreography synced with main blade Truth Pulse wave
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

// Display mode chamber: remains in resting ambient pulse when blade is dark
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

// Subtle dimmed accent glow when saber is idle
template <class DEFAULT_ACCENT = VeritorDefaultAccent>
using VeritorPommelIdleT = Mix<Int<8000>, Black, VeritorAccentColorT<DEFAULT_ACCENT>>;

// Active AudioFlicker accent glow synced to sound output while ignited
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
#define VERITOR_CRYSTAL_SLOT(main_c, accent_c, pulse_c) StylePtr<VeritorCrystalChamberT<main_c, accent_c, pulse_c>>(),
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

// Full custom preset with explicit main, accent, and pulse color overrides
#define VERITOR_PRESET_COLOR_PULSE(font, track, name, main_color, accent_color, pulse_color) {font, track, StylePtr<VeritorMainBladeT<main_color, pulse_color>>(), VERITOR_CRYSTAL_SLOT(main_color, accent_color, pulse_color) VERITOR_POMMEL_SLOT(accent_color) name}

// Display-only preset (main dark with 1-hour auto-off; chamber/pommel ambient)
#define VERITOR_DISPLAY_PRESET_COLOR(font, track, name, main_color, accent_color) {font, track, StylePtr<VeritorMainDisplay>(), VERITOR_CRYSTAL_DISPLAY_SLOT(main_color, accent_color) VERITOR_POMMEL_DISPLAY_SLOT(accent_color) name}

// Standard preset using default Veritor pulse color with custom main/accent colors
#define VERITOR_PRESET_COLOR(font, track, name, main_color, accent_color) VERITOR_PRESET_COLOR_PULSE(font, track, name, main_color, accent_color, VeritorDefaultPulseColor)

// Convenience presets using all Veritor V3 default colors
#define VERITOR_PRESET(font, track, name) VERITOR_PRESET_COLOR(font, track, name, VeritorDefaultMain, VeritorDefaultAccent)

#define VERITOR_DISPLAY_PRESET(font, track, name) VERITOR_DISPLAY_PRESET_COLOR(font, track, name, VeritorDefaultMain, VeritorDefaultAccent)

#endif // CONFIG_STYLES
#endif // VERITOR_H
