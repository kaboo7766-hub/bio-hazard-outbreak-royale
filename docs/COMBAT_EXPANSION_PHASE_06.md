# Combat Expansion — Phase 06

## Player melee prototype
- Added a dedicated Melee input action.
- Forward sphere sweep from the player camera direction, configurable damage/range/radius and attack cooldown.
- Each actor can only be damaged once per swing.
- Uses Unreal point damage so health components and damage receivers can react.

## Input setup
In Project Settings → Input → Action Mappings, add Melee and bind a keyboard/gamepad key. Keep existing Fire and Reload mappings.

## Test checklist
- Put a damageable infected Blueprint in front of the player.
- Verify one swing causes one damage event, repeated swings respect cooldown, and walls/geometry block the Pawn-channel trace as configured.
- Tune range and radius after animation montage timing is added.

## Limitations
This is gameplay logic only. No melee weapon mesh, montage, hit-stop, camera shake, sound, blood/impact VFX, combo chain, stamina cost or dedicated server validation has been authored or tested. The sweep uses the Pawn collision channel; adjust collision presets if enemies do not respond.
