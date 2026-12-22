#ifdef CONFIG_STYLES
#ifndef VERITOR_STYLES_H
#define VERITOR_STYLES_H

// 1. Base Palette
using VeritorMainColor = OrangeRed;         // Rgb<255, 14, 0>
using VeritorAccentColor = DarkOrange;      // Rgb<255, 68, 0>
using VeritorPulseColor = Rgb<255, 45, 0>;  // Slightly brighter pulse
using VeritorBlastColor = Amber;            // Rgb<255, 135, 0>
using VeritorClashColor = Rgb<255, 215, 0>; // Gold
using VeritorSwingColor = Amber;            // Rgb<255, 191, 0>
using VeritorMeltColor = Rgb<255, 235, 0>;  // Amber-Gold
using VeritorDragColor = Yellow;            // Rgb<255, 255, 0>
using VeritorOffColor = Rgb<0, 0, 0>;       // Black (for Mix<> compatibility)

// 2. Ignited Core
using VeritorIgnitedCore = Pulsing<VeritorMainColor, VeritorPulseColor, 2200>;

// 3. Truth Pulse Wave (~3/4" white band: 400ms base hold -> 750ms up -> 750ms down)
using VeritorTruthPulseWave = TrConcat<
    TrInstant,
    AlphaL<White, Bump<Int<0>, Int<700>>>, TrDelay<400>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<0>>,
    TrWaveX<White, Int<750>, Int<700>, Int<750>, Int<32768>>,
    TrFade<150>>;

// 4. Main Blade Ignition / Retraction
using VeritorBladeInOut = InOutTrL<TrWipe<200>, TrWipeIn<250>, Black>;

// 5. Ignition-synced Truth Pulse
using VeritorIgnitionPulse = TransitionEffectL<
    TrConcat<
        TrInstant,
        AlphaL<Black, Int<0>>, TrDelay<750>,
        VeritorTruthPulseWave>,
    EFFECT_IGNITION>;

// 6. Combat & Effect Layers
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

using VeritorMelt = LockupTrL<
    AlphaL<Mix<TwistAngle<>, VeritorMainColor, VeritorMeltColor>, SmoothStep<Int<28000>, Int<5000>>>,
    TrWipeIn<600>, TrFade<300>, SaberBase::LOCKUP_MELT>;

// 7. Utility Layer
using VeritorBatteryLevel = TransitionEffectL<
    TrConcat<
        TrInstant,
        AlphaL<Mix<BatteryLevel, Red, Green>, SmoothStep<BatteryLevel, Int<-10>>>,
        TrDelay<2500>, TrFade<500>>,
    EFFECT_BATTERY_LEVEL>;

// 8. Complete Hilt-Agnostic Main Blade Stack
using VeritorMainBlade = Layers<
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
    VeritorBladeInOut>;

#endif // VERITOR_STYLES_H
#endif // CONFIG_STYLES