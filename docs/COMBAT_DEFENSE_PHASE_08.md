# Combat Defense Phase 08

## Player blocking
- Hold the `Block` input action to guard against frontal attacks.
- A successful block reduces incoming damage using `BlockDamageMultiplier` (default 0.35).
- Each blocked hit consumes stamina (`BlockStaminaCostPerHit`, default 6).
- Blocking only protects against attackers in the player's forward hemisphere.
- If stamina is insufficient, the guard drops and full damage is applied.
- Release the input to stop blocking.

## Unreal setup
Create a legacy Action Mapping named `Block` and bind it to a convenient keyboard/gamepad key. For Enhanced Input projects, create an equivalent Input Action and route Started/Completed to StartBlock/StopBlock.

## Tuning
Adjust damage multiplier and stamina cost on the player character defaults. A multiplier of 0.35 means 35% of incoming damage remains.

## Limitations
This is a gameplay foundation only. It does not yet include shield/weapon guard animations, hit reactions, parry timing, directional UI, or montage-driven transitions. Compile and test in Unreal before treating it as production-ready.
