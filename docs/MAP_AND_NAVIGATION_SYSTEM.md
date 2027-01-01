# Player Map & Navigation — BIO-HAZARD: OUTBREAK ROYALE

## Player-facing map
- Full-screen world map from pause menu and compact minimap/compass in the HUD.
- Player position and facing direction, waypoint pin, objective markers, safehouses, discovered resources and companions.
- Marker visibility filters and map legend.
- Fog of war: undiscovered sectors remain hidden; explored areas persist in local save.
- Zoom, pan, recenter-on-player and north-up/player-up modes.
- Optional route line and compass guidance to selected waypoint.
- Data-driven markers for mission designers.

## Navigation behavior
1. Player selects a discovered location or active objective.
2. Game stores the waypoint in world coordinates.
3. Navigation system calculates a path over the level NavMesh.
4. HUD displays direction, distance and route hints; route updates as the player moves.
5. If destination is unreachable, show an unavailable-route state.
6. Story objectives may update or clear the waypoint when completed.

## World authoring
- Create a consistent world-to-map coordinate transform for each map tile/World Partition region.
- Supply readable top-down map textures per region, with separate icon layers.
- Place NavMeshBoundsVolumes over walkable spaces and validate path connectivity.
- Add map marker components to mission targets, safehouses, loot areas and companion actors.
- Do not reveal undiscovered enemy positions unless gameplay rules permit.

## UI widgets to author in Unreal
- WBP_MapScreen: large map texture, zoom/pan, legend, marker list and waypoint selection.
- WBP_Minimap: player arrow, nearby discovered markers and optional route segment.
- WBP_Compass: heading and waypoint bearing/distance.
- WBP_MapMarker: icon, label and selected state.

Bind these widgets to UOutbreakMapSubsystem. Convert world coordinates to map UV using authored region bounds; do not assume world X/Y are already normalized. The C++ subsystem supplies marker data, waypoint storage, distance, bearing and NavMesh route points. UMG assets and map artwork still need to be authored and tested in Unreal Editor.

## Demo map
The first demo is a compact, walkable Nova-Bridge hospital district with hospital entrance and interior, nearby street, alley and a small safehouse. Include a starting point, one mission objective, supply pickups and one companion marker. Provide NavMesh coverage, blocked-route handling, minimap player arrow and a full-screen map with zoom/recenter.

## Validation
- Verify coordinate alignment at map corners and center.
- Verify route updates, unreachable destinations, map bounds and world streaming.
- Verify hidden enemies and mission spoilers are not exposed.
- Test readability and performance on PC and Android screen sizes.
