# BIO-HAZARD: OUTBREAK ROYALE

An Unreal Engine 5 third-person open-world survival horror action project set in Nova-Bridge, 2028.

## Approved direction
- World size: Large, connected multi-district city.
- Platforms: Windows PC first; Android is a later optimization/port target.
- Modes: Offline campaign and online play.
- Online: Co-op (initial target 2–4 players) plus a planned PvPvE mode.
- Gameplay: Mixed survival horror, exploration, tactical gunplay, melee combat, missions, scavenging and boss encounters.
- Visual direction: Realistic atmosphere with scalable rendering for integrated and entry-level GPUs.

## Core world locations
1. Abandoned Hospital
2. Underground Metro
3. Chemical Plant
4. Quarantine Camp
5. Coastal Harbor
6. Residential Districts

## Development principles
- Build and validate a playable offline vertical slice before expanding online systems.
- Use server-authoritative replication for online gameplay.
- Use World Partition and data-driven points of interest for the large world.
- Keep a low-end scalability profile; do not promise frame rates before profiling real target hardware.
- Keep third-party assets in their original licensed packages; this repository contains project code, configuration and documentation, not purchased asset payloads.

## Repository layout
- `Unreal/` Unreal Engine project source and configuration.
- `docs/` game design, architecture, asset shortlist and roadmap.
- `Website/` companion project website.

## Current status
Foundation and documentation stage. This is not yet a complete playable game. The first milestone is a hospital-blockout offline prototype with movement, one infected AI, basic combat, loot and extraction.

## Open in Unreal Engine
Open `Unreal/OutbreakRoyale.uproject` with a compatible Unreal Engine 5 installation. Confirm the engine version and compile the C++ project before adding marketplace assets.
