# Combat Skills and Unarmed Survival — Phase 07

## Added
- Combat skills component with skill points and five unarmed-combat ranks.
- Unarmed rank increases punch damage, reduces attack cooldown and lowers dodge stamina cost.
- Punching spends stamina; the player can still fight when the firearm component has no ammo or is unavailable.
- Dodge action uses movement input (or a backward step when stationary), consumes stamina and has a short cooldown.

## Progression hooks
- Award points from missions, boss encounters or survival challenges using AddSkillPoints.
- In a future skill-tree UI, call UpgradeUnarmedCombat after checking available points.
- Rank 0 starts at 35 damage; each rank adds 7 damage, up to rank 5. Cooldown bottoms at 0.475 seconds at rank 5; dodge cost decreases by 1.5 stamina per rank.

## Input setup
Add Action Mappings named Melee and Dodge in Project Settings → Input. Bind them to suitable keys/gamepad buttons. Existing Fire/Reload mappings remain unchanged.

## Limitations
No weapon-drop actor, disarm animation, block/parry, combo animation, invulnerability frames, or skill-tree UI has been authored yet. Dodge is a movement burst, not a guaranteed damage-avoidance window. Compile and test in the target Unreal version before treating it as production-ready.
