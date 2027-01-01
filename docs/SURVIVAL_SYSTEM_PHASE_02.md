# Survival foundation — Phase 02

This phase adds a reusable C++ survival component to the player character.

## Implemented in source
- Health, stamina, hunger, and thirst values clamped to 0–100.
- Hunger and thirst decrease over time using editable per-minute rates.
- Empty hunger and thirst apply configurable health damage over time.
- Sprinting drains stamina; stamina regenerates while not sprinting.
- Sprint is denied when health is zero or stamina is depleted, and the character returns to walk speed when stamina runs out.
- Blueprint-callable damage, healing, stamina restore, food/water consumption, and survival-rate adjustment functions.
- OnSurvivalChanged delegate for a future UMG HUD to update bars and values.

## Defaults
- Hunger loss: 0.8 points/minute.
- Thirst loss: 1.2 points/minute.
- Sprint drain: 22 points/second.
- Stamina recovery: 18 points/second.
- Starvation damage: 0.5 health/second.
- Dehydration damage: 1.0 health/second.

These are tuning placeholders, not final balance. Designers should tune them after playtesting.

## Still required in Unreal Editor
- Compile the project with the target Unreal Engine version.
- Bind OnSurvivalChanged to UMG health/stamina/hunger/thirst widgets.
- Add inventory item definitions and actual pickup actors.
- Add animations, audio feedback, damage sources, food/water world pickups, and save-game persistence.
- Test the rates and sprint behavior on PC and Android.

This source addition is not a compiled or playable build.