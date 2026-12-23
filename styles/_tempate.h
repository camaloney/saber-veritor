// ============================================================================
// MODULAR BLADE STYLE TEMPLATE (ProffieOS 8.x) — #define Drop-In Edition
// ============================================================================
// FILE LOCATION:
//   ProffieOS/config/my_sabers/styles/_template.h
//
// OVERVIEW:
//   This modular structure separates your hilt hardware from your blade styles
//   so your configs stay clean, readable, and easy to reuse across multiple
//   sabers—even if they have completely different blade setups:
//
//   - Works across different hilt layouts: Feature guards (`HILT_HAS_CRYSTAL_CHAMBER`,
//     `HILT_HAS_POMMEL`) let the exact same style file compile on a 1-blade hilt,
//     a 2-blade hilt, or a 3-blade hilt without editing the style code.
//   - Readable, self-documenting presets: Replacing giant walls of nested
//     `StylePtr<...>()` code with named macros like `LUKE_PRESET(...)` makes
//     your `CONFIG_PRESETS` list easy to scan and tweak at a glance.
//   - Zero-friction pasting: Using `#define` lets you drop raw `StylePtr<...>()`
//     lines straight from a font readme, Fett263 Style Library, or Style Editor
//     without stripping `StylePtr<` and `>()` or writing C++ templates.
//   - Safe to upgrade & organize: Keeping everything in `config/my_sabers/`
//     prevents your custom work from getting mixed in with stock ProffieOS
//     configs when you update ProffieOS later.
//
// ============================================================================
// COMPLETE STEP-BY-STEP INSTRUCTIONS
// ============================================================================
//
// STEP 1 — CREATE THE DIRECTORY STRUCTURE (One-Time Setup)
//   Inside your `ProffieOS/config/` folder, create `my_sabers/` and a
//   `styles/` subfolder inside it so everything looks like this:
//
//     ProffieOS/
//     ├── ProffieOS.ino
//     └── config/
//         ├── my_sabers/
//         │   ├── 89sabers-config.h     <-- Hilt hardware/presets config
//         │   └── styles/
//         │       ├── _template.h       <-- This master template (keep untouched)
//         │       └── luke.h            <-- Your copied style file (Step 3)
//         └── (original stock configs...)
//
// STEP 2 — CREATE / MOVE YOUR HILT-SPECIFIC CONFIG FILE (One-Time Per Hilt)
//   Move or create your hilt's main config file inside `config/my_sabers/`
//   and give it a clear name matching the hilt, for example:
//     `ProffieOS/config/my_sabers/89sabers-config.h`
//     (Other examples: `starkiller.h`, `talon.h`, `korvus.h`)
//
// STEP 3 — COPY & RENAME THIS TEMPLATE
//   Duplicate `config/my_sabers/styles/_template.h` into the same `styles/`
//   folder and rename the copy to match your style:
//     Example: `config/my_sabers/styles/luke.h`
//
// STEP 4 — FIND & REPLACE `MYSTYLE` IN YOUR NEW FILE (Case-Sensitive!)
//   Open `config/my_sabers/styles/luke.h`, turn ON "Match Case" in your
//   editor's Find & Replace, and replace:
//     `MYSTYLE`  --->  `LUKE`   (all uppercase — your style name)
//   (No other renames needed!)
//
// STEP 5 — PASTE YOUR MAIN BLADE STYLE (Required)
//   Scroll down to STEP 5 in `config/my_sabers/styles/luke.h` and paste the
//   FIRST `StylePtr<...>()` line from your font readme or config.
//   Keep `StylePtr<` and `>()`. Just DROP the trailing comma `,`.
//
// STEP 6 — CRYSTAL CHAMBER & POMMEL (Optional — Mirrors Main Blade by Default)
//   By default, both reuse `MYSTYLE_MAIN_BLADE()` so your entire saber matches
//   the same color and behavior automatically. Only edit STEP 6 if you want
//   custom crystal chamber or pommel behavior instead of mirroring.
//
// STEP 7 — DISPLAY MODE (Optional)
//   Scroll down to STEP 7 if you want a dark-blade display preset (with a
//   1-hour auto-off timer) that keeps the crystal chamber / pommel lit.
//
// STEP 8 — UPDATE YOUR HILT CONFIG FILE (e.g., `89sabers-config.h`)
//   Scroll down to STEP 8 at the bottom of this file for the exact lines to
//   copy-paste into `config/my_sabers/89sabers-config.h`.
//
// STEP 9 — POINT `ProffieOS.ino` TO YOUR HILT CONFIG FILE
//   Open `ProffieOS/ProffieOS.ino` and update `#define CONFIG_FILE` to point
//   to your hilt config inside `config/my_sabers/`.
//   Example (in `ProffieOS/ProffieOS.ino`):
//     #define CONFIG_FILE "config/my_sabers/89sabers-config.h"
//
// ============================================================================
// UNDERSTANDING A MULTI-LINE PRESET YOU MIGHT BE COPYING FROM:
//   Example from a font readme:
//
//     { "Luke;common", "tracks/Luke.wav",
//       StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Green,White>,AudioFlicker<Green,White>>,White>,400,800>>(),
//       StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Green,White>,AudioFlicker<Green,White>>,White>,400,800>>(),
//       "LukeGreen" },
//
//   What each line actually is:
//     Line 1: `"Luke;common"`       -> Font folder (goes in CONFIG_PRESETS)
//             `"tracks/Luke.wav"`   -> Music track (goes in CONFIG_PRESETS)
//     Line 2: `StylePtr<...>(),`    -> Blade 1 = MAIN BLADE  (paste in STEP 5)
//     Line 3: `StylePtr<...>(),`    -> Blade 2 = extra blade (often just a
//                                      copy-pasted duplicate of Blade 1!)
//     Line 4: `"LukeGreen"`         -> Preset display name (NOT part of Line 3!)
// ============================================================================

#ifndef MYSTYLE_H
#define MYSTYLE_H

#ifdef CONFIG_STYLES

// ============================================================================
// STEP 5: MAIN BLADE STYLE (Edit in: `config/my_sabers/styles/luke.h`)
// ----------------------------------------------------------------------------
// 1. Delete the placeholder `StylePtr<...>()` line below.
// 2. Paste your FIRST `StylePtr<...>()` line in its place.
// 3. Keep `StylePtr<` and `>()`.
// 4. REMOVE the trailing comma `,` at the end of the line!
//
// LUKE EXAMPLE:
//   #define LUKE_MAIN_BLADE() \
//       StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Green,White>,AudioFlicker<Green,White>>,White>,400,800>>()
// ============================================================================
#define MYSTYLE_MAIN_BLADE()                                                         \
  /* Replace this line with your pasted StylePtr<...>() (drop the trailing comma) */ \
  StylePtr<InOutHelper<SimpleClash<Lockup<Blast<Green, White>, AudioFlicker<Green, White>>, White>, 400, 800>>()

// ============================================================================
// STEP 6: CRYSTAL CHAMBER & POMMEL (Optional — Mirrors Main Blade by Default)
// Edit in: `config/my_sabers/styles/luke.h`
// ----------------------------------------------------------------------------
// - Leave `#ifdef HILT_HAS_CRYSTAL_CHAMBER` and `#ifdef HILT_HAS_POMMEL` alone.
//   That way this same file compiles cleanly on hilts that don't have them.
// - By default, both reuse `MYSTYLE_MAIN_BLADE()` so your entire saber matches
//   the same color and behavior automatically (no extra pasting required).
// - If you DO want custom behavior for the crystal chamber or pommel, replace
//   `MYSTYLE_MAIN_BLADE()` with your own `StylePtr<...>()` (drop the comma):
//
// LUKE EXAMPLE (custom pulsing crystal chamber instead of mirroring):
//   #define LUKE_CRYSTAL_BLADE() \
//       StylePtr<Pulsing<Green, Rgb<0,80,0>, 2500>>()
// ============================================================================
#ifdef HILT_HAS_CRYSTAL_CHAMBER
#define MYSTYLE_CRYSTAL_BLADE() MYSTYLE_MAIN_BLADE()
#endif // HILT_HAS_CRYSTAL_CHAMBER

#ifdef HILT_HAS_POMMEL
#define MYSTYLE_POMMEL_BLADE() MYSTYLE_MAIN_BLADE()
#endif // HILT_HAS_POMMEL

// ============================================================================
// STEP 7: DISPLAY MODE (Optional — Shelf Display Preset)
// Edit in: `config/my_sabers/styles/luke.h`
// ----------------------------------------------------------------------------
// Dark main blade with a 1-hour auto-off timer (3,600,000 ms).
// By default, crystal chamber / pommel mirror `MYSTYLE_CRYSTAL_BLADE()` and
// `MYSTYLE_POMMEL_BLADE()`—replace them here if you want a separate resting
// glow while on a display stand.
// ============================================================================
// Default: Main blade stays OFF (Black) and auto-shuts off after 1 hour (3,600,000 ms)
#define MYSTYLE_MAIN_DISPLAY() \
  StylePtr<Layers<Black, TransitionEffectL<TrConcat<TrDelayX<Int<3600000>>, TrDoEffect<TrInstant, EFFECT_FAST_OFF>>, EFFECT_IGNITION>, InOutTrL<TrInstant, TrFade<250>, Black>>>()

#ifdef HILT_HAS_CRYSTAL_CHAMBER
#define MYSTYLE_CRYSTAL_DISPLAY() MYSTYLE_CRYSTAL_BLADE()
#endif // HILT_HAS_CRYSTAL_CHAMBER

#ifdef HILT_HAS_POMMEL
#define MYSTYLE_POMMEL_DISPLAY() MYSTYLE_POMMEL_BLADE()
#endif // HILT_HAS_POMMEL

// ============================================================================
// INTERNAL: VARIABLE-BLADE PRESET MACROS (Do Not Edit)
// ----------------------------------------------------------------------------
// Automatically expands blades in order:
//   Main -> Crystal Chamber (if HILT_HAS_CRYSTAL_CHAMBER) -> Pommel (if HILT_HAS_POMMEL)
// ============================================================================
#ifdef HILT_HAS_CRYSTAL_CHAMBER
#define MYSTYLE_CRYSTAL_SLOT() MYSTYLE_CRYSTAL_BLADE(),
#define MYSTYLE_CRYSTAL_DISPLAY_SLOT() MYSTYLE_CRYSTAL_DISPLAY(),
#else
#define MYSTYLE_CRYSTAL_SLOT()
#define MYSTYLE_CRYSTAL_DISPLAY_SLOT()
#endif

#ifdef HILT_HAS_POMMEL
#define MYSTYLE_POMMEL_SLOT() MYSTYLE_POMMEL_BLADE(),
#define MYSTYLE_POMMEL_DISPLAY_SLOT() MYSTYLE_POMMEL_DISPLAY(),
#else
#define MYSTYLE_POMMEL_SLOT()
#define MYSTYLE_POMMEL_DISPLAY_SLOT()
#endif

#define MYSTYLE_PRESET(font, track, name) \
  {font, track,                           \
   MYSTYLE_MAIN_BLADE(),                  \
   MYSTYLE_CRYSTAL_SLOT()                 \
       MYSTYLE_POMMEL_SLOT()              \
           name}

#define MYSTYLE_DISPLAY_PRESET(font, track, name) \
  {font, track,                                   \
   MYSTYLE_MAIN_DISPLAY(),                        \
   MYSTYLE_CRYSTAL_DISPLAY_SLOT()                 \
       MYSTYLE_POMMEL_DISPLAY_SLOT()              \
           name}

#endif // CONFIG_STYLES
#endif // MYSTYLE_H

// ============================================================================
// STEP 8: UPDATE YOUR HILT CONFIG FILE
// Edit in: `config/my_sabers/89sabers-config.h`
// ----------------------------------------------------------------------------
// 8a) Under `#ifdef CONFIG_STYLES` (AFTER your `HILT_HAS_...` defines),
//     include your new style file relative to `config/my_sabers/`:
//
//     #include "styles/luke.h"
//
// 8b) Under `#ifdef CONFIG_PRESETS`, add your preset(s):
//
//     LUKE_PRESET("Luke;common", "tracks/Luke.wav", "LukeGreen"),
//     // Optional Display Mode preset:
//     LUKE_DISPLAY_PRESET("Luke;common", "tracks/Luke.wav", "Luke Display"),
//
// 8c) BRAND-NEW HILT CONFIG? Copy-paste the feature defines & matching
//     `blades[]` skeleton below into `config/my_sabers/89sabers-config.h`
//     (adjust pin names and pixel counts to match your hilt):
//
//     // --- Under #ifdef CONFIG_TOP ---
//     #define NUM_BLADES 3                // Match the number of blades below
//     #define HILT_HAS_CRYSTAL_CHAMBER    // Comment out if hilt has no crystal
//     #define HILT_HAS_POMMEL             // Comment out if hilt has no pommel
//
//     // --- Under #ifdef CONFIG_BLADES ---
//     // Blade order MUST match the preset macros: Main -> Crystal -> Pommel
//     BladeConfig blades[] = {
//       { 0,
//         WS281XBladePtr<128, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3>>(),  // 1. Main Blade
//         SubBlade(0, 1, WS281XBladePtr<2, blade2Pin, Color8::GRB, PowerPINS<bladePowerPin4>>()),   // 2. Crystal Chamber
//         WS281XBladePtr<4, blade3Pin, Color8::GRB, PowerPINS<bladePowerPin5>>(),                   // 3. Pommel
//         CONFIGARRAY(presets)
//       },
//     };
//
// ============================================================================
// STEP 9: POINT `ProffieOS.ino` TO YOUR HILT CONFIG FILE
// Edit in: `ProffieOS/ProffieOS.ino`
// ----------------------------------------------------------------------------
// Open `ProffieOS/ProffieOS.ino`, find the `#define CONFIG_FILE` line near
// the top, comment out any old config, and point it to your hilt file:
//
//     #define CONFIG_FILE "config/my_sabers/89sabers-config.h"
//
// Then compile & upload!
// ============================================================================