// ============================================================================
// torn_indara_config.h
// Hilt:        Torn / Master Indara
// Board:       Proffieboard v2.2 (ProffieOS 8.10)
// Buttons:     1 Button (PWR only)
// Blades:      1 Main Blade (36", 132 pixels, bladePin)
// Features:    WebUSB, Edit Mode, SAVE_STATE enabled
// ============================================================================

#ifdef CONFIG_TOP
#include "../proffieboard_v2_config.h"
#define NUM_BLADES 1
#define NUM_BUTTONS 1
#define VOLUME 1800
const unsigned int maxLedsPerStrip = 144;
#define CLASH_THRESHOLD_G 3.0
#define ENABLE_AUDIO
#define ENABLE_MOTION
#define ENABLE_WS2811
#define ENABLE_SD
#define ENABLE_SERIAL
#define SAVE_STATE
#define ENABLE_ALL_EDIT_OPTIONS
#define DISABLE_DIAGNOSTIC_COMMANDS
#endif

#ifdef CONFIG_PROP
#include "../../props/saber_fett263_buttons.h"
#endif

#ifdef CONFIG_PRESETS

// Clean base blade template with responsive clash/blast/lockup/drag/melt
using StandardMainBlade = Layers<
    AudioFlicker<RotateColorsX<Variation, DeepSkyBlue>, RotateColorsX<Variation, Blue>>,
    TransitionEffectL<TrConcat<TrInstant, AlphaL<White, Bump<Int<16384>, Int<12800>>>, TrFade<300>>, EFFECT_BLAST>,
    ResponsiveClashL<White, TrInstant, TrFade<200>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>,
    LockupTrL<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<16000>>>, TrInstant, TrFade<250>, SaberBase::LOCKUP_NORMAL>,
    LockupTrL<AlphaL<BrownNoiseFlickerL<Yellow, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>,
    LockupTrL<AlphaL<Mix<TwistAngle<>, OrangeRed, Yellow>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>,
    InOutTrL<TrWipe<250>, TrWipeIn<300>, Black>,
    TransitionEffectL<TrConcat<TrInstant, AlphaL<Mix<BatteryLevel, Red, Green>, SmoothStep<BatteryLevel, Int<-10>>>, TrDelay<2000>, TrFade<500>>, EFFECT_BATTERY_LEVEL>>;

using RedMainBlade = Layers<
    AudioFlicker<RotateColorsX<Variation, Red>, RotateColorsX<Variation, Rgb<128, 0, 0>>>,
    TransitionEffectL<TrConcat<TrInstant, AlphaL<White, Bump<Int<16384>, Int<12800>>>, TrFade<300>>, EFFECT_BLAST>,
    ResponsiveClashL<White, TrInstant, TrFade<200>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>,
    LockupTrL<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<16000>>>, TrInstant, TrFade<250>, SaberBase::LOCKUP_NORMAL>,
    LockupTrL<AlphaL<BrownNoiseFlickerL<Yellow, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>,
    LockupTrL<AlphaL<Mix<TwistAngle<>, OrangeRed, Yellow>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>,
    InOutTrL<TrWipe<250>, TrWipeIn<300>, Black>,
    TransitionEffectL<TrConcat<TrInstant, AlphaL<Mix<BatteryLevel, Red, Green>, SmoothStep<BatteryLevel, Int<-10>>>, TrDelay<2000>, TrFade<500>>, EFFECT_BATTERY_LEVEL>>;

using GreenMainBlade = Layers<
    AudioFlicker<RotateColorsX<Variation, Green>, RotateColorsX<Variation, Rgb<0, 128, 0>>>,
    TransitionEffectL<TrConcat<TrInstant, AlphaL<White, Bump<Int<16384>, Int<12800>>>, TrFade<300>>, EFFECT_BLAST>,
    ResponsiveClashL<White, TrInstant, TrFade<200>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>, Int<20000>>,
    LockupTrL<AlphaL<AudioFlickerL<White>, Bump<Scale<BladeAngle<>, Scale<BladeAngle<0, 16000>, Int<4000>, Int<26000>>, Int<6000>>, Int<16000>>>, TrInstant, TrFade<250>, SaberBase::LOCKUP_NORMAL>,
    LockupTrL<AlphaL<BrownNoiseFlickerL<Yellow, Int<300>>, SmoothStep<Int<30000>, Int<5000>>>, TrWipeIn<400>, TrFade<300>, SaberBase::LOCKUP_DRAG>,
    LockupTrL<AlphaL<Mix<TwistAngle<>, OrangeRed, Yellow>, SmoothStep<Int<28000>, Int<5000>>>, TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>,
    InOutTrL<TrWipe<250>, TrWipeIn<300>, Black>,
    TransitionEffectL<TrConcat<TrInstant, AlphaL<Mix<BatteryLevel, Red, Green>, SmoothStep<BatteryLevel, Int<-10>>>, TrDelay<2000>, TrFade<500>>, EFFECT_BATTERY_LEVEL>>;

Preset presets[] = {
    {"Ani-Mation", "tracks/BattleOfHeros.wav", StylePtr<StandardMainBlade>(), "Ani-Mation"},
    {"Obi EP3", "tracks/hellstyle.wav", StylePtr<StandardMainBlade>(), "Obi EP3"},
    {"Dmaul", "tracks/hellstyle.wav", StylePtr<RedMainBlade>(), "Darth Maul"},
    {"THE BEGGINER", "tracks/Luke.wav", StylePtr<StandardMainBlade>(), "The Beginner"},
    {"L-Skywalker", "tracks/hanszimmer.wav", StylePtr<GreenMainBlade>(), "L-Skywalker"},
    {"Emperor", "tracks/BattleOfHeros.wav", StylePtr<RedMainBlade>(), "Emperor"},
    {"Angelic Plazma", "tracks/Angelic Plazma.wav", StylePtr<StandardMainBlade>(), "Angelic Plazma"},
    {"DSR", "tracks/Dark Path.wav", StylePtr<RedMainBlade>(), "DSR"},
    {"ThePrize", "tracks/The Highlander Theme.wav", StylePtr<StandardMainBlade>(), "The Prize"},
    {"Sebulba", "tracks/sebulba.wav", StylePtr<RedMainBlade>(), "Sebulba"},
    {"STARGATE", "tracks/Stargate.wav", StylePtr<StandardMainBlade>(), "Stargate"},
    {"(Heavy)", "tracks/mando.wav", StylePtr<StandardMainBlade>(), "Heavy"},
    {"ElectricEssence", "tracks/mars.wav", StylePtr<StandardMainBlade>(), "Electric Essence"},
    {"Jurassic", "tracks/Jurassic Park.wav", StylePtr<GreenMainBlade>(), "Jurassic"},
    {"JUMPBIKE", "tracks/Endor.wav", StylePtr<StandardMainBlade>(), "Jumpbike"},
    {"UnHinged", "tracks/mars.wav", StylePtr<RedMainBlade>(), "UnHinged"},
    {"ULTRON", "tracks/The Avengers.wav", StylePtr<RedMainBlade>(), "Ultron"},
    {"RgueCmdr", "tracks/KyloRen.wav", StylePtr<RedMainBlade>(), "Rogue Commander"},
    {"SmthFuzz", "tracks/mercury.wav", StylePtr<RedMainBlade>(), "SmthFuzz"},
    {"SmthGrey", "tracks/mercury.wav", StylePtr<StandardMainBlade>(), "SmthGrey"},
    {"SmthJedi", "tracks/uranus.wav", StylePtr<GreenMainBlade>(), "SmthJedi"},
    {"TthCrstl", "tracks/mars.wav", StylePtr<StandardMainBlade>(), "TthCrstl"},
    {"TeenysSF", "tracks/mercury.wav", StylePtr<StandardMainBlade>(), "TeenysSF"},
    {"BOBAS1E5MANDO ", "tracks/mercury.wav", StylePtr<GreenMainBlade>(), "Boba Mando"},
    {"FALLENORDERCALBUNDLE", "tracks/uranus.wav", StylePtr<StandardMainBlade>(), "Cal Kestis"},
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