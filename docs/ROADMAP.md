# Development Roadmap

## Phase 0 — Foundation (current)
- Approve large world, offline + online, mixed gameplay.
- Establish Unreal project structure and source-control rules.
- Lock initial performance test profile and asset evaluation checklist.

## Phase 1 — Offline vertical slice
- Greybox one hospital block and its exterior approach.
- Third-person movement, camera, interaction and basic UI.
- One infected archetype with patrol, investigate-noise, chase and attack states.
- One firearm, one melee weapon, reload, damage and hit feedback.
- Loot pickup, small inventory, healing item and simple extraction objective.
- Local save and a short replayable mission.

**Exit criteria:** a complete 10–15 minute offline mission, no critical crashes, repeatable save/load and documented performance on target PC hardware.

## Phase 2 — Survival and content foundation
- Hunger/thirst only if they improve the intended pacing; infection exposure, healing and crafting.
- Add survivor NPCs, mission data assets and encounter director.
- Add metro and quarantine camp greyboxes.

## Phase 3 — Online co-op
- Session create/join and reconnect handling.
- Server-authoritative combat, inventory, pickups, AI and mission state.
- Replication tests with latency simulation and dedicated-server option.
- Initial supported target: 2–4 players.

## Phase 4 — Large-world expansion
- World Partition streaming, Data Layers, HLOD and district boundaries.
- Add chemical plant, residential districts and harbor.
- Optimize AI spawn budgets, actor pooling, occlusion and memory.

## Phase 5 — PvPvE prototype
- Separate match rules, extraction objectives and player-vs-player validation.
- Load test before selecting player cap. 100 players is exploratory only.
- Anti-cheat and server operations design before public testing.

## Phase 6 — PC release candidate and Android feasibility
- Accessibility, settings, save migration, crash reporting and QA.
- Android feasibility prototype with mobile materials, controls and memory budgets.
- Only commit to Android release after profiling representative devices.

## Definition of done for every milestone
- Builds from a clean checkout.
- Tested on the declared engine version and target hardware.
- No secrets or licensed asset payloads committed without permission.
- Documented known issues and reproducible test steps.
