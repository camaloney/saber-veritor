#ifdef CONFIG_TOP
#include "proffieboard_v3_config.h"
// Star Killer has 3 blades, the pommel at the bottom, the crystal chamber and the rest of the blade. The pommel and crystal chamber are wired separately from the main blade, so we can have different effects on them.  Actually the pommel consists of 9 pixels 3 and 6 but for simplicity we are combining them.
#define NUM_BLADES 3
#define NUM_BUTTONS 2
#define VOLUME 1000
const unsigned int maxLedsPerStrip = 128;
#define CLASH_THRESHOLD_G 5.0
#define ENABLE_AUDIO
#define ENABLE_MOTION
#define ENABLE_WS2811
#define ENABLE_SD
#define ENABLE_SERIAL
#define SAVE_STATE
#define SAVE_PRESET

#define ORIENTATION ORIENTATION_USB_TOWARDS_BLADE
#define DISABLE_DIAGNOSTIC_COMMANDS
#define FETT263_MULTI_PHASE

#define FETT263_TWIST_ON_NO_BM
#define FETT263_TWIST_ON
#define FETT263_TWIST_OFF
#define FETT263_STAB_ON_NO_BM
#define FETT263_STAB_ON

#define FETT263_SWING_ON_SPEED 700
#define FETT263_SWING_ON_NO_BM
#define FETT263_SWING_ON
#define FETT263_SWING_OFF

#define MOTION_TIMEOUT (3 * 60 * 1000)
#define FETT263_THRUST_ON
#define FETT263_THRUST_OFF
#define FETT263_MOTION_WAKE_POWER_BUTTON
#define FETT263_QUOTE_PLAYER_START_ON
#define ENABLE_SSD1306

// Max 20 characters
#define BLE_PASSWORD "your password"
// Max 32 characters.
#define BLE_NAME "Your Saber Name"
// Max 9 characters
#define BLE_SHORTNAME "Saber"
#endif

#ifdef CONFIG_PROP
#include "../props/saber_fett263_buttons.h"

#endif

#ifdef CONFIG_PRESETS
// ============================================================================
// VERITOR - GREY JEDI (STAGED IGNITION + 2S PAUSE + TRUTH PULSE)
// Target: Proffieboard V3 | bladePin (128 LEDs) + blade2Pin (18 LEDs)
// ============================================================================

// Shared Truth Pulse Wave (650ms base/emitter hold -> 700ms up -> 700ms down)
using VeritorTruthPulseWave = TrConcat<
    TrInstant,
    // 650ms emitter/base white hold
    AlphaL<White, SmoothStep<Int<3500>, Int<-1500>>>, TrDelay<650>,
    // 700ms visible white travel from base (0) to tip (32768)
    AlphaL<White, SmoothStep<Int<32768>, Int<-4000>>>, TrWipe<700>,
    // 700ms visible white reverse from tip (32768) back down to base (0)
    AlphaL<White, SmoothStep<Int<32768>, Int<-4000>>>, TrWipeIn<700>,
    TrFade<250>>;

// 1. MAIN BLADE STYLE (bladePin - 128 Pixels)
using VeritorMainBlade = Layers<
    // Disciplined Form II Orange Core with subtle audio-flicker
    AudioFlicker<Rgb<210, 36, 0>, Rgb<145, 20, 0>>,
    // Ignition Truth Pulse: waits 200ms (emitter snap) + 200ms (blade snap) + 2000ms (pause) = 2400ms
    TransitionEffectL<TrConcat<
                          TrInstant,
                          AlphaL<Black, Int<0>>, TrDelay<2400>,
                          VeritorTruthPulseWave>,
                      EFFECT_IGNITION>,
    // AUX Force Trigger: runs Truth Pulse immediately on demand
    TransitionEffectL<VeritorTruthPulseWave, EFFECT_FORCE>,
    // Form II Combat Effects
    LockupTrL<AudioFlickerL<White>, TrConcat<TrInstant, White, TrFade<100>>, TrFade<200>, SaberBase::LOCKUP_NORMAL>,
    SimpleClashL<White, 40, EFFECT_CLASH, SmoothStep<Int<16384>, Int<24000>>>,
    BlastL<White, 200, 200, 400>,
    // Staged Ignition: 200ms black delay (while emitter snaps on), then 200ms snap wipe to tip
    InOutTrL<TrConcat<TrInstant, Black, TrDelay<200>, TrWipe<200>>, TrWipeIn<250>, Black>>;

// 2. CRYSTAL CHAMBER / CORE / POMMEL STYLE (blade2Pin - 11 Actual Wired Pixels)
//    - Wiring order confirmed by test: LEDs 0-2 = Pommel (3), LEDs 3-8 = Core (6), LEDs 9-10 = Crystal (2)
//    - Ignited: All 11 pixels run the Burnt Orange -> White -> Burnt Orange -> White Truth Pulse sequence
//    - Off/Retracted: LEDs 0-8 (Pommel + Core) turn Black (off); ONLY LEDs 9-10 (2 Crystal LEDs) breathe Burnt Orange
using VeritorCrystalChamber = Layers<
    // Resting ignited state: White lock after pulse completes
    White,
    // Ignition sequence:
    //   0-2400ms:    Burnt Orange (200ms solo snap + 200ms blade snap + 2000ms pause)
    //   2400-3050ms: White hold (650ms)
    //   3050-4450ms: Burnt Orange while pulse travels up (700ms) and down (700ms) main blade
    //   4450ms+:     Returns to resting White
    TransitionEffectL<TrConcat<
                          TrInstant,
                          Rgb<210, 36, 0>, TrDelay<2400>,
                          White, TrDelay<650>,
                          Rgb<210, 36, 0>, TrDelay<1400>,
                          TrFade<250>>,
                      EFFECT_IGNITION>,
    // AUX Force Trigger: 650ms White hold -> 1400ms Burnt Orange during blade pulse -> returns to White
    TransitionEffectL<TrConcat<
                          TrInstant,
                          White, TrDelay<650>,
                          Rgb<210, 36, 0>, TrDelay<1400>,
                          TrFade<250>>,
                      EFFECT_FORCE>,
    // Rapid-retraction kill: wipes any active ignition/force transition to Black if retracted early
    TransitionEffectL<TrConcat<TrInstant, Black, TrFade<250>>, EFFECT_RETRACTION>,
    // Off state: LEDs 0-8 (Pommel + Core) stay Black (off); LEDs 9-10 (Crystal, > 26811/32768) pulse soft Burnt Orange
    InOutTrL<
        TrInstant,
        TrWipeIn<250>,
        Mix<SmoothStep<Int<26811>, Int<1>>, Black, Pulsing<Rgb<35, 5, 0>, Rgb<110, 16, 0>, 3000>>>>;
Preset presets[] = {
    {"Veritor;Ventress;common", "tracks/mars.wav",
     StylePtr<VeritorMainBlade>(),
     StylePtr<VeritorCrystalChamber>(),
     "Veritor"},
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
     // Blade 1: Main Blade (128 pixels on bladePin)
     WS281XBladePtr<128, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3>>(),
     // Blade 2: Pommel Base (9 pixels: indices 0-8 on blade2Pin)
     SubBlade(0, 8, WS281XBladePtr<11, blade2Pin, Color8::GRB, PowerPINS<bladePowerPin4>>()),
     // Blade 3: Crystal Chamber (2 pixels: indices 9-10 on blade2Pin)
     SubBlade(9, 10, NULL),
     CONFIGARRAY(presets)}};

#endif

#ifdef CONFIG_BUTTONS
Button PowerButton(BUTTON_POWER, powerButtonPin, "pow");
Button AuxButton(BUTTON_AUX, auxPin, "aux");
#endif
