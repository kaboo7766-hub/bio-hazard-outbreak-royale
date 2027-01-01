# Game Design & Technical Architecture

## Vision
BIO-HAZARD: OUTBREAK ROYALE is a cinematic third-person open-world survival action-adventure. It is **not limited to zombies**. The player explores a dangerous world where infected, hostile human factions, wildlife and environmental threats create different kinds of encounters.

## World and setting
Nova-Bridge is a large coastal region in 2028 after the V-Strain disaster and the collapse of normal authority. Omni-Gen's experiments are part of the central mystery, but the wider world includes survivor communities, contested settlements, wilderness, industrial facilities and abandoned infrastructure.

### Planned regions
- Nova-Bridge urban districts and residential neighborhoods.
- Abandoned hospital and research facilities.
- Underground metro and service tunnels.
- Chemical plant and industrial yards.
- Quarantine camp and survivor settlements.
- Coastal harbor, docks and cargo areas.
- Outskirts, forests, hills and rural roads.

Use World Partition, Data Layers and HLODs. Build regions in stages rather than attempting the entire world at once.

## Main protagonist and companions
The player controls a central protagonist. Companions travel with the protagonist, assist in combat and exploration, and can be directed or assigned roles. Initial companion concepts:
- Captain Jack “Ghost” Vance — combat leadership, rifles and tactical awareness.
- Dr. Elena Rostova — medical support, treatment and biological research.
- Kaito “Kage” Sato — stealth, scouting and precision attacks.
- Zoe “Rebel” Carter — traps, scavenging and improvised equipment.

Companions should have distinct AI behaviors, equipment, skill progression, dialogue, loyalty/relationship development and contextual animations. The player can issue simple commands such as follow, hold position, defend, attack target and regroup. Avoid making companions invulnerable or purely decorative.

## Gameplay pillars

### Survival
- Health, stamina, hunger, thirst and exposure/temperature.
- Medical treatment, infection hazards and recovery.
- Limited carrying capacity, equipment durability and resource scarcity.
- Safehouses, storage, rest and preparation for expeditions.

### Combat and enemies
- Firearms, melee, improvised weapons, traps and stealth takedowns.
- Human hostile factions with different tactics and equipment.
- Infected creatures as one enemy family, with varied behavior and threat levels.
- Wildlife and environmental hazards where they strengthen exploration.
- Boss and elite encounters with readable telegraphs and multiple tactics.

### Exploration and world interaction
- Traversal including sprinting, crouching, jumping, climbing, vaulting and swimming where supported by the environment.
- Enterable buildings, searchable containers, locked areas, puzzles and environmental storytelling.
- Dynamic weather, day/night and world encounters.
- Vehicles are a later milestone, subject to world scale and performance.

### Crafting and progression
- Gather, salvage, craft, repair and upgrade.
- Build or improve safehouses and defenses.
- Skill progression for protagonist and companions.
- Faction reputation and mission choices that affect access and outcomes.

## Animation and presentation
Target high-quality animation rather than relying on static zombie movement:
- Full locomotion set: idle, walk, jog, sprint, crouch and directional starts/stops.
- Traversal: jump, land, vault, climb, mantle and swim as applicable.
- Combat: aim, fire, reload, weapon switching, melee combos, blocks, dodges, takedowns and hit reactions.
- Survival interactions: loot, search, heal, craft, carry, revive and operate doors/objects.
- Companion animation: follow spacing, cover, revive, assist, gestures and contextual reactions.
- Motion matching or equivalent high-quality locomotion may be evaluated, but must be profiled on target devices.
Use compatible skeletons, retargeting, animation montages, IK and motion warping where appropriate. Mobile uses reduced-cost animation and effects while preserving readable movement.

## Game modes
### Offline story
Complete core story and survival gameplay without internet. AI companions and enemies, local saves and scalable world simulation.
### Online co-op
Initial target 2–4 players. Server-authoritative combat, inventory transactions, mission state, companion/enemy ownership and pickups. Design the architecture so offline systems can run without a network session.
### PvPvE (later)
Optional competitive mode with rival players, human factions and infected threats. Player capacity is determined only after load testing; 100 players is exploratory, not a launch promise.

## Platforms and performance
Windows PC and Android are target platforms. PC is the first development baseline, then Android gets a dedicated profile:
- PC: scalable Low/Medium/High settings, keyboard/mouse and controller.
- Android: touch controls, device-tier profiles, lower memory budgets, simplified materials, reduced crowd/AI counts and carefully chosen texture sizes.
- Do not promise identical assets, effects or frame rates on PC and mobile.
- Profile on representative integrated-GPU PCs and Android devices before setting minimum requirements.
- Keep ray tracing and expensive global illumination optional, never required for the minimum profile.

## Unreal architecture
- C++ for reusable gameplay systems; Blueprint for tuning, encounter scripting and UI.
- Character components: Health, Stamina, SurvivalNeeds, Inventory, Equipment, Interaction, Combat and StatusEffects.
- Companion AI: perception, navigation, squad command interface, behavior/state trees and companion progression.
- Enemy AI: faction-specific behavior, perception, tactical cover and encounter director.
- SaveGame: offline profile, world state, companion state and progression.
- World: World Partition, Data Layers, HLOD and authored POIs.
- Networking: server authority, validated RPCs, replication relevancy and bandwidth budgets.

## First vertical slice
A small but polished open area around the hospital and nearby streets, with the protagonist, one recruitable AI companion, survival resources, scavenging/crafting, human hostile enemies and infected, a basic mission, traversal and combat animation, save/load and a clear extraction or safehouse objective.

## Out of scope for the first prototype
A complete continent-sized map, 100-player sessions, full vehicle ecosystem, every planned companion, final cinematic asset library and guaranteed simultaneous high-end visuals on PC and mobile. These require staged development and measured tests.
