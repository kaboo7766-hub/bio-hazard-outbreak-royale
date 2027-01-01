# Game Design & Technical Architecture

## High concept
BIO-HAZARD: OUTBREAK ROYALE is a third-person survival horror action game set in Nova-Bridge, a quarantined coastal city controlled by Omni-Gen after the V-Strain outbreak in 2028.

## Approved product scope
- Large open world: one connected city divided into streamed districts and authored points of interest.
- Offline + online: the story and core survival loop must work without a network connection; online sessions add co-op and a separate PvPvE experience.
- Mixed gameplay: exploration, horror, scavenging, tactical shooting, melee combat, crafting, missions, boss fights and extraction.
- Target platforms: PC first; Android only after performance, memory and input feasibility are proven.
- Visual direction: realistic atmosphere with scalable rendering for integrated and entry-level GPUs.

## Player characters
- Captain Jack “Ghost” Vance: combat leader, rifle and knife, threat awareness.
- Dr. Elena Rostova: field medic and scientist, healing and temporary resistance.
- Kaito “Kage” Sato: stealth specialist, suppressed weapons and silent takedowns.
- Zoe “Rebel” Carter: traps, scavenging and close-range weapons.

## World districts
1. Abandoned Hospital — tutorial, medical supplies, first V-Strain evidence.
2. Underground Metro — dark traversal, sound-driven threats and shortcuts.
3. Chemical Plant — toxic V-Gas zones, environmental puzzles and crafting resources.
4. Quarantine Camp — survivor factions, military remnants and side missions.
5. Coastal Harbor — extraction routes, cargo yards and late-game encounters.
6. Residential Districts — enterable buildings, resources and environmental storytelling.

## Core gameplay loop
Scout → enter a risk zone → manage noise and resources → fight or evade infected → collect evidence and supplies → complete objective → extract or return to a safehouse → upgrade equipment.

## Modes
### Offline campaign
Local save, AI companions/survivors and AI infected. No online dependency for core progression.
### Online co-op
Initial technical target: 2–4 players in listen-server or dedicated-server sessions. Server-authoritative health, inventory transactions, damage, AI state and mission completion.
### PvPvE
A separate optional mode where player squads compete while facing AI infected and world hazards. Player capacity beyond the initial co-op target is a research milestone, not a committed launch feature.

## Unreal architecture
- C++ for foundational gameplay systems; Blueprint for tuning, encounter scripting and UI composition.
- GameInstance: local profile, save selection and session orchestration.
- GameMode: authoritative rules per offline/online mode.
- GameState: replicated world and match state.
- PlayerState: replicated player identity and match-level stats.
- Character/Controller: movement, camera, input and combat requests.
- Components: Health, Inventory, Interaction, Weapon, StatusEffects and Noise.
- AI: perception, navigation, behavior trees/state trees and spawn director.
- World: World Partition, Data Layers, HLOD and authored POI sublevels.
- Networking: server authority, RPC validation, replication relevancy and bandwidth budgets.

## Performance strategy
Start with a conservative Low profile for integrated GPUs: 720p test baseline, scalable shadows, limited effects, restrained foliage density, pooled actors and capped AI counts. Avoid requiring ray tracing, Nanite or Lumen in the minimum profile. Profile each district on real target hardware; Android requires a separate mobile content and memory budget.

## Out of scope for the first prototype
Full city, 100-player PvPvE, complete Android port, final cinematic assets and monetization. These depend on a validated vertical slice and performance tests.
