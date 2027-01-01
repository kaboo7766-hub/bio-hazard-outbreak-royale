# Infected Enemy — Phase 05

## Implemented source foundation
- Reusable health component: receives standard Unreal damage, broadcasts health changes and death, supports healing.
- Infected character: configurable health through its component, basic chase-compatible movement speed, melee damage inside a short range, attack cooldown, death collision/movement shutdown and delayed cleanup.
- AI controller: periodically finds the local player and requests NavMesh path following while inside detection range.

## Unreal Editor setup
1. Compile the project and create a Blueprint child of `AOutbreakInfectedCharacter`.
2. Assign a skeletal mesh, Anim Blueprint, capsule dimensions and suitable collision.
3. Set AI Controller Class to `AOutbreakInfectedAIController` and Auto Possess AI to Placed in World or Spawned.
4. Place a NavMeshBoundsVolume over walkable areas and press P to verify coverage.
5. Place the infected Blueprint in a test map and test detection, pursuit, melee range, damage and death.
6. Ensure the player has a damage receiver/health system before testing enemy damage.

## Known limitations
This is a starter AI, not production enemy behavior. It has no perception/line-of-sight, sound investigation, patrol route, animation, hit reactions, stagger, special attacks, multiplayer authority or threat selection. The player currently has survival health values but must be connected to standard damage reception before enemy hits reduce that health. No Unreal compile or packaged test has been run yet.
