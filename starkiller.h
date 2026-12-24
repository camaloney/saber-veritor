// ============================================================================
// 89Sabers Starkiller - Proffieboard v3.9 / ProffieOS 8.10
// Hardware:
//   Blade 1 (SubBlade 2-127): Main Blade (126 pixels)
//   Blade 2 (SubBlade 0-1)  : Crystal Chamber (2 pixels, shared data line)
//   Blade 3 (blade2Pin)     : Pommel Base (9 pixels)
// ============================================================================

#ifdef CONFIG_TOP
#include "../proffieboard_v3_config.h"
#define NUM_BLADES 3
#define NUM_BUTTONS 2
#define VOLUME 1500
#define ORIENTATION ORIENTATION_USB_TOWARDS_BLADE
const unsigned int maxLedsPerStrip = 144;
#define CLASH_THRESHOLD_G 3.5
#define ENABLE_AUDIO
#define ENABLE_MOTION
#define ENABLE_WS2811
#define ENABLE_SD
#define SHARED_POWER_PINS
#define DISABLE_DIAGNOSTIC_COMMANDS
#define ENABLE_ALL_EDIT_OPTIONS
#define FETT263_EDIT_MODE_MENU
#define FETT263_DUAL_MODE_SOUND
#define FETT263_CLASH_STRENGTH_SOUND
#define FETT263_MAX_CLASH 16
#define FETT263_SAY_BATTERY_PERCENT
#define FETT263_MOTION_WAKE_POWER_BUTTON
#define FETT263_TWIST_ON
#define FETT263_TWIST_OFF
#define FETT263_STAB_ON
#define FETT263_THRUST_ON
#define FETT263_SWING_ON
#define FETT263_SWING_ON_SPEED 400
#define FETT263_FORCE_PUSH_ALWAYS_ON
#define FETT263_FORCE_PUSH_LENGTH 5
#define FETT263_BATTLE_MODE_START_ON
#define FETT263_SPECIAL_ABILITIES
#define SAVE_STATE
#define SAVE_PRESET
#define MOUNT_SD_SETTING

#define MOTION_TIMEOUT (1 * 60 * 1000)
#define IDLE_OFF_TIME (5 * 60 * 1000)
#endif // CONFIG_TOP

#ifdef CONFIG_PROP
#include "../../props/saber_fett263_buttons.h"
#endif // CONFIG_PROP

#ifdef CONFIG_STYLES
// Declare Starkiller's hardware features before including hilt-agnostic styles
#define HILT_HAS_CRYSTAL_CHAMBER
#define HILT_HAS_POMMEL
using SithMain = Red;
using SithAccent = Rgb<120, 0, 0>;
using SithPulse = Rgb<255, 60, 0>;
using JediBlueMain = Rgb<0, 80, 255>;
using JediBlueAccent = Rgb<0, 15, 150>;
using JediBluePulse = Rgb<0, 180, 255>;
using JediGreenMain = Green;
using JediGreenAccent = Rgb<0, 100, 15>;
using JediGreenPulse = Rgb<120, 255, 0>;
#include "styles/veritor.h"
#include "styles/vader.h"
#include "styles/ventress.h"
#endif // CONFIG_STYLES

#ifdef CONFIG_PRESETS
Preset presets[] = {
    // ============================================================================
    // Preset Definition Convention (NUM_BLADES = 3 via SubBlade)
    // ----------------------------------------------------------------------------
    // Physical blade order in blades[] MUST match slot order:
    //   1. Main Blade
    //   2. Crystal Chamber
    //   3. Pommel Base
    //
    // Definitions for what constitutes each blade are defined in the hilt's
    // config file inside the "BladeConfig blades[]" array.
    //
    // Modular Styles (e.g., styles/veritor.h):
    //   - Declare HILT_HAS_CRYSTAL_CHAMBER and HILT_HAS_POMMEL in CONFIG_STYLES
    //     before #include-ing the style file.
    //   - Use the style's preset macro so fonts, tracks, and names stay local to
    //     this hilt's SD card layout:
    //       VERITOR_PRESET("Veritor;common", "tracks/mars.wav", "Veritor"),
    //       VERITOR_DISPLAY_PRESET("VeritorDisplay;Veritor;common", "", "Veritor Display"),
    //   - For convenience, if there is a display variant for a style, define it
    //     in the same style file.
    //
    // Standalone / Legacy Presets:
    //   - Must supply exactly 3 StylePtr<>() entries matching the blade order above.
    //   - Use StylePtr<Black>(), in slot 2 (Crystal Chamber) as a temporary filler
    //     until a preset is migrated to a modular style file.
    // ============================================================================
    VERITOR_PRESET("Veritor;common", "tracks/mars.wav", "Veritor"),
    VERITOR_DISPLAY_PRESET("VeritorDisplay;Veritor;common", "", "Veritor Display"),
    // VERITOR_PRESET_COLOR_PULSE("Vader;common", "tracks/DV6.wav", "Sith", SithMain, SithAccent, SithPulse),
    // VERITOR_PRESET_COLOR_PULSE("OB3;common", "tracks/OB4.wav", "Jedi Blue", JediBlueMain, JediBlueAccent, JediBluePulse),
    // VERITOR_PRESET_COLOR_PULSE("luke;common", "tracks/Luke6.wav", "Jedi Green", JediGreenMain, JediGreenAccent, JediGreenPulse),
    VADER_PRESET("Vader;common", "tracks/DV6.wav", "Vader"),
    VENTRESS_PRESET("Ventress;common", "tracks/ventress.wav", "Ventress"),
    // ------------------------------------------------------------------------
    // TODO: Paste your existing stock presets (GD -> Vortex) here.
    // Because NUM_BLADES is now 3, add StylePtr<Black>(), as the 2nd style
    // (Crystal Chamber slot) on each until they are externalized.
    // ------------------------------------------------------------------------
};

BladeConfig blades[] = {
    {0,
     // Blade 1: Main Blade (pixels 2-127 of 128-pixel strip)
     SubBlade(2, 127, WS281XBladePtr<128, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3>>()),
     // Blade 2: Crystal Chamber (pixels 0-1, shares Blade 1 data line)
     SubBlade(0, 1, NULL),
     // Blade 3: Pommel Base (9 pixels on blade2Pin)
     WS281XBladePtr<9, blade2Pin, Color8::GRB, PowerPINS<bladePowerPin4, bladePowerPin5>>(),
     CONFIGARRAY(presets)}};
#endif // CONFIG_PRESETS

#ifdef CONFIG_BUTTONS
Button PowerButton(BUTTON_POWER, powerButtonPin, "pow");
Button AuxButton(BUTTON_AUX, auxPin, "aux");
#endif // CONFIG_BUTTONS