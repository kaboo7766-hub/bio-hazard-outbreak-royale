# Weapon and combat foundation — Phase 04

## Implemented in C++
- Player weapon component with configurable damage, range, fire interval, magazine capacity and reload duration.
- Hitscan fire using the player's view direction and Visibility collision channel.
- Point damage is applied to hit actors through Unreal's damage system.
- Magazine and reserve ammunition counters, reload timer, and Blueprint delegates for HUD updates.
- Player input actions named Fire and Reload call the weapon component.
- Player character now explicitly declares its inventory component member, matching the component initialized in its constructor.

## Default prototype tuning
- Magazine: 30 rounds.
- Reserve: 90 rounds.
- Damage: 24 per hit.
- Reload: 2.1 seconds.
- Trace range: 12,000 Unreal units.
- Fire interval: 0.12 seconds.

## Unreal Editor setup still required
- Add legacy input Action Mappings named Fire and Reload, or migrate these bindings to Enhanced Input assets.
- Assign a weapon mesh, muzzle socket, firing/reload animations, audio, recoil, spread and impact effects.
- Create enemy actors with health/damage handling; this component currently sends standard point damage and does not create enemy AI.
- Build weapon/ammo HUD and connect OnWeaponChanged.
- Compile and test in the project's exact Unreal version; no compile or packaged build is claimed.
