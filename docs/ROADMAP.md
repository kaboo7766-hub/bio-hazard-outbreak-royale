# Development Roadmap

## Phase 0 — Foundation and design lock
- Establish the broad survival open-world direction; not a zombie-only game.
- PC and Android are target platforms with separate scalability profiles.
- Organize Unreal project architecture, input, source control and performance baselines.

## Phase 1 — Core offline vertical slice
- Greybox a small hospital block and connected street/wilderness edge.
- Implement protagonist movement, camera, sprint, crouch, jump and basic traversal.
- Add one AI companion with follow, hold, defend and regroup commands.
- Add survival basics: health, stamina, hunger/thirst prototype and inventory.
- Add scavenging, simple crafting, healing and safehouse storage.
- Add one human enemy archetype and one infected archetype.
- Implement firearm and melee combat with hit reactions and animation feedback.
- Add one short mission, local save/load and a playable start-to-finish loop.\n- Add a title/pause settings menu with graphics presets and per-category controls.\n- Add full-screen map, minimap, compass, selectable waypoint and NavMesh route guidance.

**Exit criteria:** a stable 10–20 minute offline experience with companion behavior, survival, exploration and varied combat. Test on a real PC target and record performance.

## Phase 2 — Animation and survival depth
- Expand locomotion, vaulting, climbing, aiming, reload, melee, takedown and interaction animations.
- Add animation retargeting, IK and motion warping where suitable.
- Improve companion combat, revive, cover and contextual behavior.
- Add equipment durability, resource scarcity, crafting recipes and shelter upgrades.
- Add more human factions, infected types and wildlife/environmental threats.

## Phase 3 — World expansion
- Build residential district, metro and quarantine settlement as separate POIs.
- Add day/night, weather, dynamic encounters and mission chains.
- Add vehicles only after traversal and world streaming are stable.
- Use World Partition, Data Layers, HLOD and memory budgets.

## Phase 4 — Android feasibility and production profile
- Establish Android project settings, touch controls and UI scale.
- Create mobile material/effect variants and texture budgets.
- Reduce AI and crowd counts by device tier.
- Profile thermal behavior, memory, battery and sustained frame pacing on real devices.
- Do not claim Android support until packaged builds run on representative phones.

## Phase 5 — Online co-op
- Session creation/join, reconnect and party flow.
- Replicate combat, survival, inventory, companion orders, AI and mission state.
- Server-authoritative validation and latency testing.
- Initial supported target: 2–4 players.

## Phase 6 — PvPvE and release preparation
- Prototype rival player factions and extraction objectives.
- Load-test before deciding maximum player count.
- QA, accessibility, localization, crash reporting and platform certification.
- Expand content only when performance and stability targets are met.

## Definition of done
Every milestone must build from a clean checkout, be tested on declared hardware, include reproducible test steps and disclose known issues. Do not commit purchased asset payloads unless their license permits it.


## Combat Defense Phase 08
- Player frontal blocking with stamina cost and damage reduction.
- Configure the `Block` input action in Unreal.
- Next: parry timing, grapple escape, weapon disarm/drop reactions, and combat animations.
