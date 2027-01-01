# Nova-Bridge Residential District — Phase 01

## Objective
Build the first explorable urban slice for BIO-HAZARD: OUTBREAK ROYALE: a fictional coastal residential district after the V-Strain outbreak. Establish scale, routes, sightlines and traversal blockers before final art integration.

## Greybox footprint and contents
- Planned footprint: approximately 1.2 km × 1.2 km; reduce after traversal and performance tests if needed.
- Main cross-shaped roads, two secondary streets and residential blocks.
- Eight building masses with varied heights and broken roofline silhouettes.
- Rubble piles at road edges for cover and partial obstructions.
- Six abandoned-car greybox silhouettes, each assembled from body, cabin and wheel masses.
- Collision on ground, roads, buildings, rubble and vehicle placeholders.

## First playable-character milestone
1. Place AOutbreakDistrictBlockout in a test level.
2. Place AOutbreakRoyaleCharacter at the central road intersection and set it as the GameMode default pawn.
3. Confirm MoveForward, MoveRight, Turn, LookUp and Sprint input mappings in project settings.
4. Add a NavMeshBoundsVolume over walkable streets and intended building interiors; rebuild navigation.
5. Test traversal around rubble and vehicle silhouettes; fix blocked or narrow routes.
6. Add a temporary safehouse entrance and objective marker through the existing map subsystem.

## District composition
- Residential blocks: damaged apartment buildings around the perimeter and secondary streets.
- Street spine: two wide main roads intersecting at the district center.
- Side lanes: narrower streets create exploration routes and ambush sightlines.
- Vehicle dressing: abandoned sedans and utility vehicles; replace placeholders with licensed optimized assets later.
- Destruction dressing: collapsed facade chunks, broken walls, exposed rebar, shattered glass, cables, smoke stains, burned signage and scattered household debris.

## Art direction
Grounded photorealistic survival horror: overcast coastal atmosphere, dusty concrete, faded paint, rust and water damage. Vary structural damage; some buildings remain standing while others have partial facade or roof collapse. Avoid making every surface equally destroyed.

## Asset and performance rules
- No paid Marketplace/Fab payloads are included in this phase.
- Replace primitives with licensed modular building, road, debris and vehicle assets after scale approval.
- Use modular kits, instancing and HLODs/World Partition for repeated props.
- Author separate PC and Android scalability variants. Android requires reduced material complexity, shadow distance, debris density and draw distance.
- Vehicle placeholders are static silhouettes, not drivable vehicles.

## Completion criteria
- The district actor appears in-editor and generates the greybox.
- Player can spawn, move and sprint around central roads and building perimeter.
- Buildings, rubble and vehicle placeholders have collision.
- Navigation mesh covers intended walkable area.
- Traversal testing identifies blocked routes, excessive sightlines and performance hotspots.

## Limitations
This commit adds a procedural greybox actor and production plan only. It does not create final realistic building meshes, textures, destructible physics, drivable vehicles, a finished level, UMG, enemy AI or a tested packaged build. Unreal Editor compilation and in-level validation are still required.
