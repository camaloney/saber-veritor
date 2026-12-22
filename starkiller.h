#ifdef CONFIG_TOP
// Star killer uses Proffie v3.9 board with no Bluetooth module.
#include "../proffieboard_v3_config.h"
// Star Killer has 2 blades, the pommel at the bottom (the pommel consists of 9 pixels 3 and 6 but for simplicity we are combining them) and and the main blade (the crystal is actually part of the main blade, but for simplicity we are combining them). The crystal chamber is 2 pixels (9 and 10) but for simplicity we are combining them as well. The pommel and crystal chamber are on the same pin, but they are separate blades.
#define NUM_BLADES 2
#define NUM_BUTTONS 2
#define VOLUME 1000
const unsigned int maxLedsPerStrip = 128;
#define CLASH_THRESHOLD_G 3.5
#define ENABLE_AUDIO
#define ENABLE_MOTION
#define ENABLE_WS2811
#define ENABLE_SD
#define ENABLE_SERIAL
#define SAVE_STATE
#define SAVE_PRESET

#define ORIENTATION ORIENTATION_USB_TOWARDS_BLADE
#define DISABLE_DIAGNOSTIC_COMMANDS
// Need to turn off MULTI_PHASE to use user effects
// #define FETT263_MULTI_PHASE

#define FETT263_TWIST_ON_NO_BM
#define FETT263_TWIST_ON
#define FETT263_TWIST_OFF
#define FETT263_STAB_ON_NO_BM
#define FETT263_STAB_ON

#define FETT263_SWING_ON_SPEED 700
#define FETT263_SWING_ON_NO_BM
#define FETT263_SWING_ON
#define FETT263_SWING_OFF

#define MOTION_TIMEOUT (1 * 60 * 1000)
#define FETT263_THRUST_ON
#define FETT263_THRUST_OFF
#define FETT263_MOTION_WAKE_POWER_BUTTON
#define FETT263_QUOTE_PLAYER_START_ON
#define FETT263_SAY_BATTERY_PERCENT

// #define FETT263_MULTI_PHASE to enable Truth Pulse as User Effects
#define FETT263_SPECIAL_ABILITIES
// No LCD in this saber, so we are disabling the SSD1306 display.
// #define ENABLE_SSD1306

// Max 20 characters
// #define BLE_PASSWORD "your password"
// Max 32 characters.
// #define BLE_NAME "Your Saber Name"
// Max 9 characters
// #define BLE_SHORTNAME "Saber"

// Veritor timers to turn off everything possible five minutes after ignition turned off.
#define IDLE_OFF_TIME (5 * 60 * 1000)

#endif

#ifdef CONFIG_PROP
#include "../../props/saber_fett263_buttons.h"

#endif
#ifdef CONFIG_STYLES

// 1. Base Palette
using VeritorMainColor = OrangeRed;         // Rgb<255, 14, 0>
using VeritorAccentColor = DarkOrange;      // Rgb<255, 68, 0>
using VeritorBlastColor = Amber;            // Rgb<255, 135, 0>
using VeritorClashColor = Rgb<255, 215, 0>; // Gold
using VeritorSwingColor = Amber;            // Rgb<255, 191, 0>
using VeritorMeltColor = Rgb<255, 235, 0>;  // Amber-Gold
using VeritorDragColor = Yellow;            // Rgb<255, 255, 0>
using VeritorOffColor = Rgb<0, 0, 0>;       // Black (can't use the Black type because it is used in the Mix<> template)

using VeritorPulseColor = Rgb<255, 45, 0>; // Rgb<255, 45, 0> (slightly brighter than main color for pulsing effect)
// using VeritorPulseColor = OrangeRed;
// 2. Scaled Off-State Shades
using VeritorChamberPeak = Mix<Int<18000>, Black, VeritorMainColor>;
using VeritorChamberLow = Mix<Int<4000>, Black, VeritorAccentColor>;
using VeritorPommelRest = Mix<Int<8000>, Black, VeritorAccentColor>;

// 3. Spatial Mask (Crystal Chamber = pixels 0 and 1 of Blade 1)
using VeritorCrystalMask = SmoothStep<Int<320>, Int<-64>>;

// 4. Off-State (Retracted) Behaviors
using VeritorChamberRest = Layers<
    VeritorOffColor,
    AlphaL<Pulsing<VeritorChamberLow, VeritorChamberPeak, 3000>, VeritorCrystalMask>>;
using VeritorPommelIdle = VeritorPommelRest;

// 5. Ignited Core Appearances
// using VeritorIgnitedCore = AudioFlicker<VeritorMainColor, VeritorAccentColor>;
using VeritorIgnitedCore = Pulsing<
    VeritorMainColor,
    VeritorPulseColor,
    2200>;
using VeritorPommelActive = AudioFlicker<VeritorAccentColor, Mix<Int<20000>, Black, VeritorAccentColor>>;

// 6. Truth Pulse Wave (~3/4" white band: 400ms base hold -> 750ms up -> 750ms down)
using VeritorTruthPulseWave = TrConcat<
    TrInstant,
    AlphaL<White, Bump<Int<0>, Int<700>>>, TrDelay<400>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<0>>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<32768>>,
    TrFade<150>>;
// Crystal Chamber charge animation for Truth Pulse (400ms White charge -> 1500ms Burnt Orange during wave -> settles White)
using VeritorCrystalPulseAnim = TrConcat<
    TrInstant,
    White, TrDelay<400>,
    VeritorIgnitedCore, TrDelay<1500>,
    TrInstant>;

// 7. Main Blade Ignition/Retraction (Crystal pre-ignition now runs in EFFECT_PREON, so blade snaps on immediately at out.wav)
using VeritorBladeInOut = InOutTrL<
    TrWipe<200>,
    TrWipeIn<250>,
    Black>;

// 8. Crystal Chamber Behavior:
// - Preon (preon.wav)    : Crystal ignites in Burnt Orange while main blade stays dark
// - Ignition (out.wav)   : Holds Burnt Orange through blade snap-on + pause (duration of out.wav),
//                          then immediately runs the Truth Pulse synchronized with pston.wav
// - Manual (force.wav)   : Re-runs the exact same Truth Pulse crystal sequence
using VeritorCrystalIgnited = AlphaL<
    Layers<
        White,
        TransitionEffectL<
            TrConcat<
                TrInstant,
                VeritorIgnitedCore, TrDelay<750>,
                VeritorCrystalPulseAnim>,
            EFFECT_IGNITION>,
        TransitionEffectL<VeritorCrystalPulseAnim, EFFECT_FORCE>>,
    VeritorCrystalMask>;

using VeritorIgnitionPulse = TransitionEffectL<
    TrConcat<
        TrInstant,
        AlphaL<Black, Int<0>>, TrDelay<750>,
        VeritorTruthPulseWave>,
    EFFECT_IGNITION>;

// Complete Crystal Chamber behavior (preon ignition + active ignition + 250ms fade to idle rest)
using VeritorCrystalChamber = Layers<
    VeritorCrystalIgnited,
    InOutTrL<TrInstant, TrFade<250>, VeritorChamberRest>,
    TransitionEffectL<
        TrConcat<TrInstant, AlphaL<VeritorIgnitedCore, VeritorCrystalMask>, TrDelayX<WavLen<EFFECT_PREON>>, TrInstant>,
        EFFECT_PREON>>;
// Complete Pommel behavior (active darker-orange when lit + 250ms wipe to dim idle)
using VeritorPommel = Layers<
    VeritorPommelActive,
    InOutTrL<TrInstant, TrWipeIn<250>, VeritorPommelIdle>>;

// Blaster deflection: dims surrounding blade to ~35% & warms impact spot
using VeritorBlast = TransitionEffectL<
    TrConcat<
        TrInstant,
        Layers<
            // 1. Dim surrounding blade, leave deflection zone untouched
            AlphaL<
                Mix<Int<21000>, AlphaL<Black, Int<0>>, Black>,
                Scale<
                    Bump<
                        Scale<BladeAngle<>, Int<28000>, Int<8000>>,
                        Int<6000>>,
                    Int<32768>,
                    Int<0>>>,
            // 2. Warm the deflection spot
            AlphaL<
                VeritorBlastColor,
                Bump<
                    Scale<BladeAngle<>, Int<28000>, Int<8000>>,
                    Int<6000>>>>,
        TrFade<250>>,
    EFFECT_BLAST>;
using VeritorClash = ResponsiveClashL<
    VeritorClashColor,
    TrInstant,
    TrFade<200>,
    Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>,
    Int<6000>,
    Int<20000>>;
// Sustained blade lockup: flickering golden-amber bind point (no white)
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
// Swing Layer: subtle amber-gold shimmer that scales with swing speed
using VeritorSwing = AlphaL<
    AudioFlickerL<VeritorSwingColor>,
    Scale<IsLessThan<SwingSpeed<600>, Int<13600>>, Scale<SwingSpeed<600>, Int<-19300>, Int<32768>>, Int<0>>>;
// Blade Drag: intense golden-amber thermal sparks concentrated at the blade tip
using VeritorDrag = LockupTrL<
    AlphaL<
        BrownNoiseFlickerL<VeritorDragColor, Int<300>>,
        SmoothStep<Int<30000>, Int<5000>>>,
    TrWipeIn<400>,
    TrFade<300>,
    SaberBase::LOCKUP_DRAG>;

// Blade Melt: twist-controlled thermal shift at the tip from burnt orange to amber-gold
using VeritorMelt = LockupTrL<
    AlphaL<
        Mix<TwistAngle<>, VeritorMainColor, VeritorMeltColor>,
        SmoothStep<Int<28000>, Int<5000>>>,
    TrWipeIn<600>,
    TrFade<300>,
    SaberBase::LOCKUP_MELT>;

// Display only preset
// Display-mode Blade 1: Looks identical to retracted off-state (main blade dark,
// crystal chamber and 7/8" Neopixel plug pulsing slowly) and silently turns off
// after 1 hour (3,600,000 ms).
using VeritorDisplayBlade = Layers<
    VeritorChamberRest,
    TransitionEffectL<
        TrConcat<
            TrDelayX<Int<3600000>>,
            TrDoEffect<TrInstant, EFFECT_FAST_OFF>>,
        EFFECT_IGNITION>,
    InOutTrL<TrInstant, TrFade<250>, VeritorChamberRest>>;
// Display-mode Pommel (opaque black base + dim idle glow when active, 250ms wipe off)
using VeritorPommelDisplay = Layers<
    VeritorOffColor,
    InOutTrL<TrInstant, TrWipeIn<250>, VeritorPommelIdle>>;

// Battery Level Meter: fills blade from Red (low) to Green (full) for 2.5s + 500ms fade
using VeritorBatteryLevel = TransitionEffectL<
    TrConcat<
        TrInstant,
        AlphaL<
            Mix<BatteryLevel, Red, Green>,
            SmoothStep<BatteryLevel, Int<-10>>>,
        TrDelay<2500>,
        TrFade<500>>,
    EFFECT_BATTERY_LEVEL>;
#endif
#ifdef CONFIG_PRESETS

Preset presets[] = {
    {"Veritor;common", "tracks/mars.wav",
     // Blade 1: Main Blade + Parallel Crystal Chamber
     StylePtr<Layers<
         VeritorIgnitedCore,
         VeritorSwing,
         VeritorBlast,
         VeritorClash,
         VeritorLockup,
         VeritorDrag,
         VeritorMelt,
         VeritorIgnitionPulse,
         TransitionEffectL<VeritorTruthPulseWave, EFFECT_FORCE>,
         TransitionEffectL<TrDoEffect<TrInstant, EFFECT_FORCE>, EFFECT_USER3>,
         TransitionEffectL<TrDoEffect<TrInstant, EFFECT_FORCE>, EFFECT_USER4>,
         VeritorBladeInOut,
         VeritorCrystalChamber,
         VeritorBatteryLevel>>(),
     // Blade 2: Pommel Base (9 pixels - Darker Orange)
     StylePtr<
         VeritorPommel>(),
     "Veritor"},
    // TODO: Get a new sound font for display mode
    {"VeritorDisplay;Veritor;common", "",
     // Blade 1: Dark main blade + pulsing crystal chamber / 7/8" plug with 1-hour auto-off
     StylePtr<VeritorDisplayBlade>(),
     // Blade 2: Steady dim DarkOrange pommel glow
     StylePtr<VeritorPommelDisplay>(),
     "Veritor Display"},

    // ... existing presets remain below

    {"GD;common", "tracks/mobile suit.wav",
     StylePtr<InOutHelper<OnSpark<Blast<LocalizedClash<Lockup<AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, Gradient<AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, HumpFlicker<Blue, Cyan, 50>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>>, Gradient<AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, HumpFlicker<Blue, Cyan, 50>>>, Pink>, Pink>, Pink, 400>, 200, 500>>(),
     StylePtr<InOutHelper<OnSpark<Blast<LocalizedClash<Lockup<AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, Gradient<AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, HumpFlicker<Blue, Cyan, 50>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>>, Gradient<AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, AudioFlicker<DeepPink, Rgb16<38402, 0, 0>>, HumpFlicker<Blue, Cyan, 50>>>, Pink>, Pink>, Pink, 400>, 200, 500>>(), "MOBILE"},
    {"Graflex;common", "tracks/venus.wav",
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Blue, White>, AudioFlicker<Blue, White>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Blue, White>, AudioFlicker<Blue, White>>, White>, 300, 800>>(), "chunblue"},
    {"Vader;common", "tracks/Vader.wav",
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Red, White>, AudioFlicker<Red, White>>, White>, 400, 800>>(),
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Red, White>, AudioFlicker<Red, White>>, White>, 400, 800>>(), "chunRed"},

    {"luke;common", "tracks/luke.wav",
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Cyan, White>, AudioFlicker<Blue, White>>, White>, 400, 800>>(),
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Cyan, White>, AudioFlicker<Blue, White>>, White>, 400, 800>>(), "Cyan"},

    {"QGJ;common", "tracks/QGJ.wav",
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Green, White>, AudioFlicker<Green, White>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Green, White>, AudioFlicker<Green, White>>, White>, 300, 800>>(), "chungreen"},
    {"Windu;common", "tracks/Windu.wav",
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Magenta, White>, AudioFlicker<Blue, White>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Magenta, White>, AudioFlicker<Blue, White>>, White>, 300, 800>>(), "chunzise"},
    {"Shin;common", "tracks/Shin.wav",
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<OrangeRed, White>, AudioFlicker<OrangeRed, White>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<SimpleClash<Lockup<Blast<OrangeRed, White>, AudioFlicker<OrangeRed, White>>, White>, 300, 800>>(), "Shin"},
    {"SmthFuzz;common", "tracks/uranus.wav",
     StyleFirePtr<Red, Yellow>(),
     StyleFirePtr<Red, Yellow>(), "fire"},
    {"SmthGrey;common", "tracks/mercury.wav",
     StylePtr<InOutHelper<EasyBlade<OnSpark<StyleFire<Green, Chartreuse, 0, 5>, White, 200>, White>, 800, 800>>(),
     StylePtr<InOutHelper<EasyBlade<OnSpark<StyleFire<Green, Chartreuse, 0, 5>, White, 200>, White>, 800, 800>>(), "KYLO2"},
    {"AhsokaTM;common", "tracks/AhsokaTM.wav",
     StylePtr<InOutHelper<EasyBlade<OnSpark<BrownNoiseFlicker<Snow, Blue, 50>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<OnSpark<BrownNoiseFlicker<Snow, Blue, 50>>, White>, 300, 800>>(), "snowblue"},
    {"DV3;common", "tracks/DV3.wav",
     StyleFirePtr<RandomBlink<3, Red, Red>, Yellow, 1, 0, 10>(),
     StyleFirePtr<RandomBlink<3, Red, Red>, Yellow, 1, 0, 10>(), "KYLO"},
    {"luke5;common", "tracks/luke5.wav",
     StylePtr<InOutHelper<RandomPerLEDFlicker<Pulsing<Blue, InOutHelper<White, 300, 800>, 800>, Blue>, 300, 800>>(),
     StylePtr<InOutHelper<RandomPerLEDFlicker<Pulsing<Blue, InOutHelper<White, 300, 800>, 800>, Blue>, 300, 800>>(), "BLUEFLASH"},
    {"TthCrstl;common", "tracks/venus.wav",
     StylePtr<InOutHelper<EasyBlade<OnSpark<Sparkle<HotPink, Yellow>>, GreenYellow>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<OnSpark<Sparkle<HotPink, Yellow>>, GreenYellow>, 300, 800>>(), "PINK"},
    {"Fire;common", "tracks/Fire.wav",
     StylePtr<InOutHelper<EasyBlade<OnSpark<Gradient<Cylon<Red, 5, 20, Red, 30, 20, 1>, GhostWhite, Cylon<Red, 5, 20, Red, 5, 20, 1>>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<OnSpark<Gradient<Cylon<Red, 5, 20, Red, 30, 20, 1>, GhostWhite, Cylon<Red, 5, 20, Red, 5, 20, 1>>>, White>, 300, 800>>(), "Cylonwhite"},
    {"TeensySF;common", "tracks/mars.wav",
     StylePtr<InOutHelper<EasyBlade<Stripes<1000, 1000, Cyan, Magenta, Yellow, Blue>, White>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<Stripes<1000, 1000, Cyan, Magenta, Yellow, Blue>, White>, 300, 800>>(), "rainbow"},
    {"SmthJedi;common", "tracks/venus.wav",
     StylePtr<InOutHelper<EasyBlade<OnSpark<InOutTr<Azure, TrColorCycle<3000>, TrFade<500>, Green>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<OnSpark<InOutTr<Azure, TrColorCycle<3000>, TrFade<500>, Green>>, White>, 300, 800>>(), "greenflash"},
    {"RgueCmdr;common", "tracks/venus.wav",
     StylePtr<InOutHelper<EasyBlade<OnSpark<TransitionLoop<Red, TrConcat<TrFade<1000>, GreenYellow, TrFade<200>>>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<OnSpark<TransitionLoop<Red, TrConcat<TrFade<1000>, GreenYellow, TrFade<200>>>>, White>, 300, 800>>(), "CC"},
    {"luke4;common", "tracks/luke4.wav",
     StylePtr<InOutHelper<EasyBlade<OnSpark<Gradient<Blue, AudioFlicker<White, Blue>, Red, RandomFlicker<Yellow, Blue>>>, White>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<OnSpark<Gradient<Blue, AudioFlicker<White, Blue>, Red, RandomFlicker<Yellow, Blue>>>, White>, 300, 800>>(), "KK"},
    {"Rey;common", "tracks/Rey.wav",
     StylePtr<InOutHelper<EasyBlade<Sparkle<OrangeRed>, White>, 300, 800>>(),
     StylePtr<InOutHelper<EasyBlade<Sparkle<OrangeRed>, White>, 300, 800>>(), "sparkstar"},
    {"Vortex;common", "tracks/Vortex.wav",
     StylePtr<Layers<StyleFire<Stripes<2500, -5000, BrownNoiseFlicker<RotateColorsX<Variation, Rgb<255, 0, 0>>, Black, 20>, RotateColorsX<Variation, Rgb<4, 0, 8>>,
                                       BrownNoiseFlicker<Black, RotateColorsX<Variation, Rgb<115, 15, 220>>, 70>, RotateColorsX<Variation, Rgb<42, 0, 105>>>,
                               RotateColorsX<Variation, Rgb<30, 0, 66>>, 0, 5, FireConfig<2, 3000, 0>, FireConfig<2, 3000, 0>,
                               FireConfig<2, 3000, 0>, FireConfig<2, 3000, 0>>,
                     AlphaL<Stripes<2500, -3000, Red, Rgb<60, 0, 0>, Pulsing<Rgb<30, 0, 0>, Black, 800>>, SwingSpeed<600>>, LockupTrL<Layers<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>, AlphaL<White, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<10000>>>>, TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrJoinR<TrWipe<100>, TrWipeIn<100>>, White, TrJoinR<TrWipe<100>, TrWipeIn<100>>>, SaberBase::LOCKUP_NORMAL>, ResponsiveLightningBlockL<Strobe<White, AudioFlicker<White, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<White, Bump<Int<12000>, Int<18000>>>, TrFade<200>>, TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>, SparkleL<White, 100, 400>, ResponsiveStabL<Red, TrWipeIn<600>, TrWipe<600>>,
                     ResponsiveBlastL<White, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>, Int<400>>, ResponsiveClashL<White, TrInstant, TrFade<400>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>,
                     TransitionEffectL<TrConcat<TrInstant, AudioFlickerL<White>, TrFade<800>>, EFFECT_IGNITION>, TransitionEffectL<TrConcat<TrInstant, HumpFlickerL<White, 40>, TrFade<1000>>, EFFECT_RETRACTION>, LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>, LockupTrL<AlphaL<Mix<TwistAngle<>, Red, Orange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>, InOutTrL<TrConcat<TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<400>, Int<300>, Int<400>, Int<32768>>, Mix<SmoothStep<Int<5500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<350>, Int<300>, Int<350>, Int<32768>>, Mix<SmoothStep<Int<11000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<300>, Int<300>, Int<300>, Int<32768>>, Mix<SmoothStep<Int<16500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<250>, Int<300>, Int<250>, Int<32768>>, Mix<SmoothStep<Int<22000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<200>, Int<300>, Int<200>, Int<32768>>, Mix<SmoothStep<Int<27500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWipeIn<200>, Mix<SmoothStep<Int<33000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrFade<300>>, TrConcat<TrWipe<200>, Mix<SmoothStep<Int<27500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<200>, Int<300>, Int<200>, Int<0>>, Mix<SmoothStep<Int<22000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<250>, Int<300>, Int<250>, Int<0>>, Mix<SmoothStep<Int<16500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<300>, Int<300>, Int<300>, Int<0>>, Mix<SmoothStep<Int<11000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<350>, Int<300>, Int<350>, Int<0>>, Mix<SmoothStep<Int<5500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<400>, Int<300>, Int<400>, Int<0>>, Black, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<400>, Int<300>, Int<400>, Int<0>>, Black, TrInstant>, Black>, TransitionEffectL<TrConcat<TrInstant, AlphaL<White, Bump<Int<0>, Int<10000>>>, TrFade<3000>, AlphaL<Orange, Bump<Int<0>, Int<8000>>>, TrFade<3000>, AlphaL<Red, Bump<Int<0>, Int<6000>>>, TrFade<2000>>, EFFECT_RETRACTION>, TransitionEffectL<TrConcat<TrFade<2000>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<255, 0, 0>>, 10>, Bump<Int<0>, Int<4000>>>, TrFade<2950>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<255, 0, 0>>, 15>, Bump<Int<0>, Int<5000>>>, TrFade<3000>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<255, 0, 0>>, 20>, Bump<Int<0>, Int<6000>>>, TrBoing<1000, 3>>, EFFECT_PREON>>>(),
     StylePtr<Layers<StyleFire<Stripes<2500, -5000, BrownNoiseFlicker<RotateColorsX<Variation, Rgb<255, 0, 0>>, Black, 20>, RotateColorsX<Variation, Rgb<4, 0, 8>>,
                                       BrownNoiseFlicker<Black, RotateColorsX<Variation, Rgb<115, 15, 220>>, 70>, RotateColorsX<Variation, Rgb<42, 0, 105>>>,
                               RotateColorsX<Variation, Rgb<30, 0, 66>>, 0, 5, FireConfig<2, 3000, 0>, FireConfig<2, 3000, 0>,
                               FireConfig<2, 3000, 0>, FireConfig<2, 3000, 0>>,
                     AlphaL<Stripes<2500, -3000, Red, Rgb<60, 0, 0>, Pulsing<Rgb<30, 0, 0>, Black, 800>>, SwingSpeed<600>>, LockupTrL<Layers<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>, AlphaL<White, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<10000>>>>, TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrJoinR<TrWipe<100>, TrWipeIn<100>>, White, TrJoinR<TrWipe<100>, TrWipeIn<100>>>, SaberBase::LOCKUP_NORMAL>, ResponsiveLightningBlockL<Strobe<White, AudioFlicker<White, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<White, Bump<Int<12000>, Int<18000>>>, TrFade<200>>, TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>, SparkleL<White, 100, 400>, ResponsiveStabL<Red, TrWipeIn<600>, TrWipe<600>>,
                     ResponsiveBlastL<White, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>, Int<400>>, ResponsiveClashL<White, TrInstant, TrFade<400>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>,
                     TransitionEffectL<TrConcat<TrInstant, AudioFlickerL<White>, TrFade<800>>, EFFECT_IGNITION>, TransitionEffectL<TrConcat<TrInstant, HumpFlickerL<White, 40>, TrFade<1000>>, EFFECT_RETRACTION>, LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>, LockupTrL<AlphaL<Mix<TwistAngle<>, Red, Orange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>, InOutTrL<TrConcat<TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<400>, Int<300>, Int<400>, Int<32768>>, Mix<SmoothStep<Int<5500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<350>, Int<300>, Int<350>, Int<32768>>, Mix<SmoothStep<Int<11000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<300>, Int<300>, Int<300>, Int<32768>>, Mix<SmoothStep<Int<16500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<250>, Int<300>, Int<250>, Int<32768>>, Mix<SmoothStep<Int<22000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<200>, Int<300>, Int<200>, Int<32768>>, Mix<SmoothStep<Int<27500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWipeIn<200>, Mix<SmoothStep<Int<33000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrFade<300>>, TrConcat<TrWipe<200>, Mix<SmoothStep<Int<27500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<200>, Int<300>, Int<200>, Int<0>>, Mix<SmoothStep<Int<22000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<250>, Int<300>, Int<250>, Int<0>>, Mix<SmoothStep<Int<16500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<300>, Int<300>, Int<300>, Int<0>>, Mix<SmoothStep<Int<11000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<350>, Int<300>, Int<350>, Int<0>>, Mix<SmoothStep<Int<5500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<255, 0, 0>>>, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<400>, Int<300>, Int<400>, Int<0>>, Black, TrWaveX<RotateColorsX<Variation, Rgb<255, 0, 0>>, Int<400>, Int<300>, Int<400>, Int<0>>, Black, TrInstant>, Black>, TransitionEffectL<TrConcat<TrInstant, AlphaL<White, Bump<Int<0>, Int<10000>>>, TrFade<3000>, AlphaL<Orange, Bump<Int<0>, Int<8000>>>, TrFade<3000>, AlphaL<Red, Bump<Int<0>, Int<6000>>>, TrFade<2000>>, EFFECT_RETRACTION>, TransitionEffectL<TrConcat<TrFade<2000>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<255, 0, 0>>, 10>, Bump<Int<0>, Int<4000>>>, TrFade<2950>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<255, 0, 0>>, 15>, Bump<Int<0>, Int<5000>>>, TrFade<3000>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<255, 0, 0>>, 20>, Bump<Int<0>, Int<6000>>>, TrBoing<1000, 3>>, EFFECT_PREON>>>(),
     "tsb"},
};

BladeConfig blades[] = {
    {0,
     // Blade 1: Main Blade + Parallel Crystal Chamber (128 pixels on bladePin)
     WS281XBladePtr<128, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3>>(),
     // Blade 2: Pommel Base (9 pixels on blade2Pin)
     WS281XBladePtr<9, blade2Pin, Color8::GRB, PowerPINS<bladePowerPin4, bladePowerPin5>>(),
     CONFIGARRAY(presets)}};

#endif

#ifdef CONFIG_BUTTONS
Button PowerButton(BUTTON_POWER, powerButtonPin, "pow");
Button AuxButton(BUTTON_AUX, auxPin, "aux");
#endif
