// ============================================================================
// torn_config.h
// Hilt:        Torn / Master Indara (clean baseline for PADAWAN ADD)
// Board:       Proffieboard v2.2 (ProffieOS 8.10)
// Buttons:     1 Button (PWR only)
// Blades:      1 Main Blade (36", 132 pixels baseline, bladePin)
// ============================================================================

#ifdef CONFIG_TOP
#include "../proffieboard_v2_config.h"
#define NUM_BLADES 1
#define NUM_BUTTONS 1
#define VOLUME 1000
const unsigned int maxLedsPerStrip = 144;
#define CLASH_THRESHOLD_G 3.0
#define ENABLE_AUDIO
#define ENABLE_MOTION
#define ENABLE_WS2811
#define ENABLE_SD
#define ENABLE_SERIAL
#define SAVE_STATE
// --- REMOVED (Edit Mode & on-the-fly editing not needed) ---
// #define ENABLE_ALL_EDIT_OPTIONS
#define MOUNT_SD_SETTING
// #define FETT263_EDIT_MODE_MENU
// #define FETT263_SPECIAL_ABILITIES
// +++ ADDED (Saves flash by disabling on-the-fly style/font/copy/blast/quote menus) +++
#define FETT263_SIMPLIFIED_PROP
#define DISABLE_COLOR_CHANGE
#define DISABLE_TALKIE
// --- END ADDED ---
#define SAVE_PRESET
#define FETT263_DUAL_MODE_SOUND
#define FETT263_CLASH_STRENGTH_SOUND
#define FETT263_MAX_CLASH 16
#define FETT263_SAY_BATTERY_PERCENT
#define FETT263_TWIST_ON
#define FETT263_TWIST_OFF
#define FETT263_FORCE_PUSH_ALWAYS_ON
#define FETT263_FORCE_PUSH_LENGTH 5

#define MOTION_TIMEOUT (1 * 60 * 1000)
#define IDLE_OFF_TIME (5 * 60 * 1000)
#endif

#ifdef CONFIG_PROP
#include "../../props/saber_fett263_buttons.h"
#endif

#ifdef CONFIG_PRESETS
// Minimal placeholder blade style so CONFIGARRAY(presets) compiles before PADAWAN ADD
using PlaceholderBlade = Layers<
    AudioFlicker<RotateColorsX<Variation, DeepSkyBlue>, RotateColorsX<Variation, Blue>>,
    InOutTrL<TrWipe<250>, TrWipeIn<300>, Black>>;

// Magma blade style (Blade 1), used by the Magma preset below
using Magma_Blade1 = Layers<
    // Base: fire effect in orange-red, tomato, yellow and red; colors follow color variation
    StyleFire<Stripes<2500, -5000, BrownNoiseFlicker<RotateColorsX<Variation, OrangeRed>, Black, 20>, RotateColorsX<Variation, Tomato>, BrownNoiseFlicker<Black, RotateColorsX<Variation, Yellow>, 70>, RotateColorsX<Variation, Red>>, RotateColorsX<Variation, Red>, 0, 5, FireConfig<2, 3000, 0>, FireConfig<2, 3000, 0>, FireConfig<2, 3000, 0>, FireConfig<2, 3000, 0>>,
    // Blade lockup: white flicker bump that follows blade angle and swing speed
    LockupTrL<Layers<
                  AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>,
                  AlphaL<White, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<10000>>>>,
              TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrInstant, White, TrFade<400>>, SaberBase::LOCKUP_NORMAL>,
    // Lightning block: white and blue strobe
    ResponsiveLightningBlockL<Strobe<White, AudioFlicker<White, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<White, Bump<Int<12000>, Int<18000>>>, TrFade<200>>, TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>,
    // Stab: red
    ResponsiveStabL<Red>,
    // Blaster deflect: white wave, size follows swing speed
    ResponsiveBlastL<White, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>>,
    // Clash: white flash, position follows blade angle
    ResponsiveClashL<White, TrInstant, TrFade<400>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>,
    // Post-retraction: red flicker fading out over 1.2 s
    TransitionEffectL<TrConcat<TrInstant, AudioFlickerL<RotateColorsX<Variation, Red>>, TrFade<1200>>, EFFECT_RETRACTION>,
    // Drag: white flicker at the tip
    LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>,
    // Melt: red/orange at the tip, shifts with wrist twist
    LockupTrL<AlphaL<Mix<TwistAngle<>, Red, Orange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>,
    // Ignition and retraction: 2 s wipe with a white spark tip
    InOutTrL<TrWipeSparkTip<White, 2000>, TrWipeInSparkTip<White, 2000>>,
    // Preon: 8 s build-up of red, yellow and orange glows growing from the hilt
    TransitionEffectL<TrConcat<TrWipe<300>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Red>, 90>, SmoothStep<Int<2000>, Int<-500>>>, TrDelay<1000>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Yellow>, 90>, SmoothStep<Int<2000>, Int<-500>>>, TrWipe<300>, AlphaL<HumpFlickerL<RotateColorsX<Variation, OrangeRed>, 60>, SmoothStep<Int<4000>, Int<-500>>>, TrDelay<1000>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Yellow>, 60>, SmoothStep<Int<4000>, Int<-500>>>, TrWipe<300>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Red>, 30>, SmoothStep<Int<6000>, Int<-500>>>, TrDelay<5100>>, EFFECT_PREON>>;

Preset presets[] = {
    // +++ ADDED (PADAWAN ADD - position 1, from magma_saber_proffie_bladestyle.txt) +++
    // Font folder "Magma" (plus shared "common" sounds), background track, style, display name
    {"Magma;common", "tracks/mars.wav",
     StylePtr<Magma_Blade1>(),
     "Magma"},
    // --- END ADDED ---
    // +++ ADDED (PADAWAN ADD - position 1, from Jurassic blade style Proffieboard.txt) +++
    {"JURASSIC;common", "tracks/Jurassic Park.wav",
     StylePtr<Layers<
         AudioFlicker<RotateColorsX<Variation, Red>, RotateColorsX<Variation, Red>>,
         AlphaL<Stripes<1000, -2000, RandomPerLEDFlicker<RotateColorsX<Variation, Red>, Black>, White, RotateColorsX<Variation, Red>, White>, SwingSpeed<600>>,
         LockupTrL<Layers<
                       AlphaL<AudioFlickerL<Yellow>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>,
                       AlphaL<Yellow, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>>, Int<10000>>>>,
                   TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrInstant, AlphaL<Mix<SmoothStep<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>>, Int<1000>>, Stripes<1500, 2000, White, Red>, Stripes<1500, -2500, White, Red>>, Int<18000>>, TrFade<400>>, SaberBase::LOCKUP_NORMAL>,
         ResponsiveLightningBlockL<Strobe<Black, AudioFlicker<Black, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<Black, Bump<Int<12000>, Int<18000>>>, TrFade<200>>, TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>,
         AlphaL<White, SmoothStep<Scale<SlowNoise<Int<1600>>, Int<1000>, Int<4000>>, Int<-4000>>>,
         ResponsiveStabL<Orange>,
         ResponsiveBlastL<Yellow, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>>,
         ResponsiveBlastWaveL<White, Int<300>, Int<100>, Int<300>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>, EFFECT_CLASH>,
         TransitionEffectL<TrConcat<TrInstant, Stripes<3000, -3500, White, RandomPerLEDFlicker<Rgb<60, 60, 60>, Black>, BrownNoiseFlicker<White, Rgb<30, 30, 30>, 200>, RandomPerLEDFlicker<Rgb<80, 80, 80>, Rgb<30, 30, 30>>>, TrFade<800>>, EFFECT_IGNITION>,
         LockupTrL<AlphaL<BrownNoiseFlickerL<Green, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>,
         LockupTrL<AlphaL<Mix<TwistAngle<>, Rgb<255, 200, 0>, DarkOrange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>,
         InOutTrL<TrWipe<500>, TrWipeInSparkTip<White, 500>>,
         TransitionEffectL<TrConcat<TrInstant, AlphaL<Mix<Trigger<EFFECT_PREON, Int<3000>, Int<2000>, Int<1000>>, BrownNoiseFlicker<Black, RotateColorsX<Variation, Red>, 100>, RandomPerLEDFlicker<RotateColorsX<Variation, Red>, Rgb<50, 50, 50>>, BrownNoiseFlicker<Mix<NoisySoundLevel, RotateColorsX<Variation, Red>, RotateColorsX<Int<4000>, RotateColorsX<Variation, Red>>>, White, 50>>, SmoothStep<Scale<NoisySoundLevel, Int<-10000>, Int<36000>>, Int<-4000>>>, TrDelay<2000>>, EFFECT_PREON>>>(),
     "Jurassic"},
    // --- END ADDED ---
    // +++ ADDED (PADAWAN ADD - position 1, from JumpBike.txt) +++
    {"JUMPBIKE;common", "tracks/Endor.wav",
     StylePtr<Layers<
         AudioFlicker<RotateColorsX<Variation, Green>, RotateColorsX<Variation, Rgb<0, 128, 0>>>,
         TransitionEffectL<TrConcat<TrFade<400>, AudioFlickerL<RotateColorsX<Variation, Rgb<150, 255, 150>>>, TrDelay<30000>, AudioFlickerL<RotateColorsX<Variation, Rgb<150, 255, 150>>>, TrFade<800>>, EFFECT_FORCE>,
         AlphaL<Stripes<2500, -3000, RotateColorsX<Variation, Green>, RotateColorsX<Variation, Rgb<0, 60, 0>>, Pulsing<RotateColorsX<Variation, Rgb<0, 30, 0>>, Black, 800>>, SwingSpeed<600>>,
         LockupTrL<Layers<
                       AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>,
                       AlphaL<White, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>>, Int<10000>>>>,
                   TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrInstant, AlphaL<Mix<SmoothStep<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>>, Int<1000>>, Stripes<1500, 2000, White, Green>, Stripes<1500, -2500, White, Green>>, Int<18000>>, TrFade<400>>, SaberBase::LOCKUP_NORMAL>,
         ResponsiveLightningBlockL<Strobe<Blue, AudioFlicker<Blue, White>, 50, 1>, TrConcat<TrInstant, AlphaL<Blue, Bump<Int<12000>, Int<18000>>>, TrFade<200>>, TrConcat<TrInstant, HumpFlickerL<AlphaL<Blue, Int<16000>>, 30>, TrSmoothFade<600>>>,
         AlphaL<White, SmoothStep<Scale<SlowNoise<Int<2000>>, Int<1000>, Int<4000>>, Int<-4000>>>,
         ResponsiveStabL<Red>,
         ResponsiveBlastL<OriginalBlastL<ResponsiveBlastWaveL<Red>>, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>>,
         ResponsiveClashL<White, TrInstant, TrFade<400>, Scale<BladeAngle<0, 16000>, Int<10000>, Int<30000>>, Int<10000>, Int<20000>>,
         TransitionEffectL<TrConcat<TrInstant, AudioFlickerL<White>, TrFade<800>>, EFFECT_IGNITION>,
         TransitionEffectL<TrConcat<TrInstant, AudioFlickerL<White>, TrFade<1500>>, EFFECT_RETRACTION>,
         LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>,
         LockupTrL<AlphaL<Mix<TwistAngle<>, Red, Orange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>,
         InOutTrL<TrWipe<300>, TrWipeInSparkTip<White, 1000>>,
         TransitionEffectL<TrConcat<TrFade<2000>, AlphaL<HumpFlickerL<Red, 10>, Bump<Int<0>, Int<4000>>>, TrFade<2950>, AlphaL<HumpFlickerL<Orange, 15>, Bump<Int<0>, Int<5000>>>, TrFade<3000>, AlphaL<HumpFlickerL<White, 20>, Bump<Int<0>, Int<6000>>>, TrBoing<1000, 3>>, EFFECT_PREON>>>(),
     "Jumpbike"},
    // --- END ADDED ---
    // +++ ADDED (PADAWAN ADD - position 1, from EE.txt) +++
    {"ElectricEssence;common", "tracks/mars.wav",
     StylePtr<Layers<
         Layers<
             AudioFlicker<RotateColorsX<Variation, Rgb<0, 40, 128>>, RotateColorsX<Variation, Rgb<0, 60, 200>>>,
             TransitionLoopL<TrWaveX<HumpFlickerL<RotateColorsX<Variation, Cyan>, 40>, Int<250>, Int<100>, Int<200>, Int<0>>>,
             TransitionLoopL<TrWaveX<HumpFlickerL<RotateColorsX<Variation, DeepSkyBlue>, 40>, Int<350>, Int<100>, Int<300>, Int<0>>>>,
         TransitionEffectL<TrConcat<TrFade<400>, AudioFlickerL<RotateColorsX<Variation, Rgb<90, 180, 255>>>, TrDelay<1000>, AudioFlickerL<RotateColorsX<Variation, Rgb<90, 180, 255>>>, TrFade<800>>, EFFECT_FORCE>,
         AlphaL<Stripes<1000, -2000, RandomPerLEDFlicker<RotateColorsX<Variation, DeepSkyBlue>, Black>, Black, RotateColorsX<Variation, DeepSkyBlue>, Black>, SwingSpeed<600>>,
         LockupTrL<White, TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrJoinR<TrWipe<100>, TrWipeIn<100>>, White, TrFade<300>>, SaberBase::LOCKUP_NORMAL>,
         ResponsiveLightningBlockL<Strobe<White, AudioFlicker<White, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<White, Bump<Int<12000>, Int<18000>>>, TrFade<200>>, TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>,
         ResponsiveStabL<Red>,
         ResponsiveBlastL<White, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>>,
         SimpleClashL<White>,
         TransitionEffectL<TrConcat<TrInstant, AudioFlickerL<RotateColorsX<Variation, Rgb<90, 180, 255>>>, TrFade<1200>>, EFFECT_IGNITION>,
         AlphaL<Black, SmoothStep<Scale<SlowNoise<Int<2400>>, Int<22000>, Int<40000>>, Int<22000>>>,
         LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>,
         LockupTrL<AlphaL<Mix<TwistAngle<>, Red, Orange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>,
         InOutTrL<TrWipeSparkTip<White, 300>, TrWipeInSparkTip<White, 500>>,
         TransitionEffectL<TrConcat<TrInstant, AlphaL<Mix<Trigger<EFFECT_PREON, Int<3000>, Int<2000>, Int<1000>>, BrownNoiseFlicker<Black, RotateColorsX<Variation, DeepSkyBlue>, 100>, RandomPerLEDFlicker<RotateColorsX<Variation, DeepSkyBlue>, Rgb<50, 50, 50>>, BrownNoiseFlicker<Mix<NoisySoundLevel, RotateColorsX<Variation, DeepSkyBlue>, RotateColorsX<Int<4000>, RotateColorsX<Variation, DeepSkyBlue>>>, White, 50>>, SmoothStep<Scale<NoisySoundLevel, Int<-10000>, Int<36000>>, Int<-4000>>>, TrDelay<6000>>, EFFECT_PREON>>>(),
     "Electric Essence"},
    // --- END ADDED ---
    // +++ ADDED (PADAWAN ADD - position 1, from Blade_Style_3.txt) +++
    {"Dmaul;common", "tracks/hellstyle.wav",
     StylePtr<Layers<AudioFlicker<RotateColorsX<Variation, Red>, RotateColorsX<Variation, Rgb<128, 0, 0>>>, AlphaL<Stripes<2500, -3000, Red, Rgb<60, 0, 0>, Pulsing<Rgb<30, 0, 0>, Black, 800>>, SwingSpeed<600>>,
                     LockupTrL<Layers<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>,
                                      AlphaL<White, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<10000>>>>,
                               TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrInstant, White, TrFade<400>>,
                               SaberBase::LOCKUP_NORMAL>,
                     ResponsiveLightningBlockL<Strobe<White, AudioFlicker<White, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<White, Bump<Int<12000>, Int<18000>>>, TrFade<200>>,
                                               TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>,
                     ResponsiveStabL<Orange, TrWipeIn<600>, TrWipe<600>>,
                     ResponsiveBlastL<White, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>, Int<400>>, ResponsiveClashL<White, TrInstant, TrFade<400>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>,
                     LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>, LockupTrL<AlphaL<Mix<TwistAngle<>, Rgb<255, 200, 0>, DarkOrange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>, InOutTrL<TrWipeSparkTip<White, 893>, TrWipeInSparkTip<White, 980>, Black>,
                     TransitionEffectL<TrConcat<TrInstant, AlphaL<White, Bump<Int<0>, Int<10000>>>, TrFade<3000>, AlphaL<Orange, Bump<Int<0>, Int<8000>>>, TrFade<3000>, AlphaL<Red, Bump<Int<0>, Int<6000>>>, TrFade<2000>>,
                                       EFFECT_RETRACTION>,
                     TransitionEffectL<TrConcat<TrInstant, AlphaL<Mix<Trigger<EFFECT_PREON, Int<3000>, Int<2000>, Int<1000>>, BrownNoiseFlicker<Black, RotateColorsX<Variation, Red>, 100>, RandomPerLEDFlicker<RotateColorsX<Variation, Red>, Rgb<50, 50, 50>>, BrownNoiseFlicker<Mix<NoisySoundLevel, RotateColorsX<Variation, Red>, RotateColorsX<Int<4000>, RotateColorsX<Variation, Red>>>, White, 50>>, SmoothStep<Scale<NoisySoundLevel, Int<-10000>, Int<36000>>, Int<-4000>>>, TrDelay<6000>>, EFFECT_PREON>>>(),
     "Darth Maul"},
    // --- END ADDED ---
    // +++ ADDED (PADAWAN ADD - position 1, from Angelic Plazma blade_2.txt) +++
    {"Angelic Plazma;common", "tracks/Angelic Plazma.wav",
     StylePtr<Layers<AudioFlicker<RotateColorsX<Variation, DeepSkyBlue>, RotateColorsX<Variation, Rgb<0, 0, 128>>>, AlphaL<White, SwingSpeed<600>>, LockupTrL<Layers<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>, AlphaL<White, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<10000>>>>, TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrInstant, AlphaL<Mix<SmoothStep<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<1000>>, Stripes<1500, 2000, White, DeepSkyBlue>, Stripes<1500, -2500, White, DeepSkyBlue>>, Int<18000>>, TrFade<400>>, SaberBase::LOCKUP_NORMAL>, ResponsiveLightningBlockL<Strobe<White, AudioFlicker<White, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<White, Bump<Int<12000>, Int<18000>>>, TrFade<200>>, TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>, AlphaL<White, SmoothStep<Scale<SlowNoise<Int<2000>>, Int<1000>, Int<4000>>, Int<-4000>>>, ResponsiveStabL<Red, TrWipeIn<600>, TrWipe<600>>, ResponsiveBlastL<White, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>, Int<400>>, ResponsiveBlastWaveL<White, Int<300>, Int<100>, Int<300>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, EFFECT_CLASH>, LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>, LockupTrL<AlphaL<Mix<TwistAngle<>, Red, Orange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>, InOutTrL<TrWipe<300>, TrWipeIn<500>, Black>>>(),
     "Angelic Plazma"},
    // --- END ADDED ---
    // +++ ADDED (PADAWAN ADD - position 1, from Blade_Style.txt) +++
    {"(Heavy);common", "tracks/mando.wav",
     StylePtr<Layers<StyleFire<StripesX<Int<3000>, Scale<SlowNoise<Int<2000>>, Int<-1000>, Int<-5000>>, BrownNoiseFlicker<RotateColorsX<Variation, Rgb<95, 0, 210>>, Black, 100>,
                                        RandomPerLEDFlicker<RotateColorsX<Variation, Rgb<21, 0, 52>>, RotateColorsX<Variation, Rgb<4, 0, 8>>>, RotateColorsX<Variation, Rgb<115, 15, 220>>, RotateColorsX<Variation, Rgb<42, 0, 105>>>,
                               RotateColorsX<Variation,
                                             Rgb<30, 0, 66>>,
                               0, 5, FireConfig<3, 3000, 0>, FireConfig<3, 3000, 0>, FireConfig<3, 3000, 0>, FireConfig<3, 3000, 0>>,
                     AlphaL<Stripes<2500, -3000, Red, Rgb<60, 0, 0>, Pulsing<Rgb<30, 0, 0>, Black, 800>>,
                            SwingSpeed<600>>,
                     LockupTrL<Layers<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Scale<SwingSpeed<100>, Int<14000>, Int<18000>>>>,
                                      AlphaL<White, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<10000>>>>,
                               TrConcat<TrInstant, White, TrFade<400>>, TrConcat<TrInstant, White, TrFade<400>>, SaberBase::LOCKUP_NORMAL>,
                     ResponsiveLightningBlockL<Strobe<White, AudioFlicker<White, Blue>, 50, 1>, TrConcat<TrInstant, AlphaL<White, Bump<Int<12000>, Int<18000>>>, TrFade<200>>,
                                               TrConcat<TrInstant, HumpFlickerL<AlphaL<White, Int<16000>>, 30>, TrSmoothFade<600>>>,
                     ResponsiveStabL<Red, TrWipeIn<600>, TrWipe<600>>, ResponsiveBlastL<White, Int<400>, Scale<SwingSpeed<200>, Int<100>, Int<400>>, Int<400>>, ResponsiveClashL<White, TrInstant, TrFade<400>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>, LockupTrL<AlphaL<BrownNoiseFlickerL<White, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>, LockupTrL<AlphaL<Mix<TwistAngle<>, Red, Orange>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>, InOutTrL<TrWipeSparkTip<White, 2056>, TrConcat<TrWipe<200>, Mix<SmoothStep<Int<27500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<95, 0, 210>>>, TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<200>, Int<300>, Int<200>, Int<0>>, Mix<SmoothStep<Int<22000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<95, 0, 210>>>, TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<250>, Int<300>, Int<250>, Int<0>>, Mix<SmoothStep<Int<16500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<95, 0, 210>>>, TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<300>, Int<300>, Int<300>, Int<0>>, Mix<SmoothStep<Int<11000>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<95, 0, 210>>>, TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<350>, Int<300>, Int<350>, Int<0>>, Mix<SmoothStep<Int<5500>, Int<-2000>>, Black, RotateColorsX<Variation, Rgb<95, 0, 210>>>, TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<400>, Int<300>, Int<400>, Int<0>>, Black, TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<400>, Int<300>, Int<400>, Int<0>>, Black, TrInstant>, Black>,
                     TransitionEffectL<TrConcat<TrInstant, AlphaL<BrownNoiseFlickerL<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<30>>, SmoothStep<Scale<SlowNoise<Int<2000>>, Int<1000>, Int<4000>>, Int<-4000>>>, TrDelay<2000>>,
                                       EFFECT_RETRACTION>,
                     TransitionEffectL<TrConcat<TrDelay<1500>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<95, 0, 210>>, 30>, Bump<Int<0>, Int<3000>>>, TrFade<2000>,
                                                AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<95, 0, 210>>, 30>, Bump<Int<0>, Int<4000>>>, TrFade<2500>, AlphaL<HumpFlickerL<RotateColorsX<Variation, Rgb<95, 0, 210>>, 30>, Bump<Int<0>, Int<5000>>>, TrBoing<1950, 7>>,
                                       EFFECT_PREON>,
                     TransitionEffectL<TrConcat<TrInstant, TransitionLoopL<TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<500>, Int<200>, Int<500>, Int<32768>>>, TrDelay<1500>,
                                                TransitionLoopL<TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<300>, Int<300>, Int<300>, Int<32768>>>, TrDelay<2000>, TransitionLoopL<TrWaveX<RotateColorsX<Variation, Rgb<95, 0, 210>>, Int<100>, Int<400>, Int<100>, Int<32768>>>, TrDelay<3000>, AlphaL<RotateColorsX<Variation, Rgb<95, 0, 210>>, Bump<Int<0>, Int<6000>>>, TrBoing<1450, 5>>,
                                       EFFECT_PREON>>>(),
     "Heavy"},

};

BladeConfig blades[] = {
    {0,
     WS281XBladePtr<132, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3>>(),
     CONFIGARRAY(presets)},
};
#endif

#ifdef CONFIG_BUTTONS
Button PowerButton(BUTTON_POWER, powerButtonPin, "pow");
#endif