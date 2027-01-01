# BIO-HAZARD: OUTBREAK ROYALE

A cinematic, third-person open-world survival action-adventure set in Nova-Bridge, 2028. The game is **not a zombie-only shooter**: infected creatures are one threat among hostile human factions, wildlife/environmental hazards and rival survivors.

## Approved vision
- **World:** Large open world with connected districts, wilderness, settlements, industrial sites, underground spaces and coastal areas.
- **Gameplay:** Survival, exploration, combat, stealth, crafting, scavenging, shelter building, missions, vehicle traversal and boss encounters.
- **Combat:** Firearms, melee, improvised weapons, traps and tactical stealth against varied enemy factions.
- **Characters:** A central protagonist supported by recruitable AI companions with distinct skills, personalities, relationship arcs and squad commands.
- **Animation:** High-quality locomotion, traversal, weapon handling, melee, takedowns, hit reactions, contextual interactions and cinematic companion behaviors.
- **Modes:** Offline story with AI companions and local saves; online co-op first, with PvPvE as a later mode.
- **Platforms:** Windows PC and Android mobile are target platforms. PC is the first production baseline; mobile gets a dedicated scalability, memory, control and content profile. Do not promise identical visual quality across devices.

## Core gameplay systems
1. Survival needs: health, stamina, hunger, thirst, temperature and infection/exposure where appropriate.
2. Scavenging and crafting: collect materials, repair equipment, craft medicine, ammunition and tools.
3. Shelter: establish safehouses, store resources, upgrade defenses and prepare expeditions.
4. Combat: ranged, melee, stealth, traps, enemy awareness and tactical squad support.
5. Companions: recruit, equip, command, heal and develop trust with AI allies.
6. World simulation: day/night, weather, hostile zones, dynamic encounters and faction activity.
7. Progression: character skills, equipment upgrades, story choices and faction reputation.

## Initial world regions
Nova-Bridge city, residential districts, abandoned hospital, underground metro, chemical/industrial zone, quarantine camp, harbor, outskirts and wilderness routes. These are a staged world plan; each region must be built and profiled incrementally.

## Unreal project
- Unreal Engine 5.6 target.
- C++ gameplay foundations and Blueprint-authored content.
- World Partition, Data Layers and HLOD for large-world streaming.
- Scalable rendering and input profiles for PC and Android.
- Offline-first architecture; server-authoritative networking for online sessions.

## Development status
This repository contains a starter foundation, design documents, configuration and early C++ character movement code. It is **not yet a complete playable game**. The next milestone is a polished offline vertical slice featuring the protagonist, one AI companion, a small open area, survival resources, multiple enemy types and combat/traversal animation.

## Build notes
Open `Unreal/OutbreakRoyale.uproject` using a compatible Unreal Engine 5.6 installation. Generate project files and compile before adding content. Marketplace assets are not included; only acquire and integrate assets under their applicable licenses.
