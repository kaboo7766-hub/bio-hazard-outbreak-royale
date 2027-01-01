# Graphics & Game Settings — BIO-HAZARD: OUTBREAK ROYALE

## Settings menu

The pause menu and title screen both expose Settings, grouped into clear tabs. All values are player-adjustable and saved locally.

### Graphics presets
- Auto (detect hardware and select a conservative starting profile)
- Low / Medium / High / Epic
- Custom (appears when an individual option is changed)

### Individual graphics controls
Each category supports Low, Medium, High and Epic where the platform supports it:
- View distance
- Anti-aliasing
- Shadows
- Global illumination
- Reflections
- Post-processing
- Texture quality
- Effects quality
- Foliage density and quality
- Shading quality
- Resolution scale (50–100%)
- V-Sync
- Frame-rate cap (30/60/90/120/144/Uncapped where supported)

### Display
- Windowed / Borderless / Fullscreen (PC)
- Resolution selector (PC)
- Brightness and safe-area/UI scale
- Motion blur toggle
- Camera shake toggle
- Field of view (PC; bounded range)
- Subtitles and subtitle size

### Controls and accessibility
- Keyboard/mouse sensitivity and invert axes
- Controller sensitivity, vibration and remapping
- Android touch layout, button size, opacity and sensitivity
- Aim assist strength
- Text size and color/contrast options

## Platform profiles

### Windows PC
Expose all supported display and graphics controls. The Auto preset uses hardware detection as a starting point, never as a permanent lock. Keep advanced lighting optional and avoid requiring ray tracing.

### Android
Use a separate mobile profile with touch controls, resolution scale, frame-rate target, effects, shadows, foliage and texture quality. Hide unsupported desktop-only controls. Add thermal-aware recommendations only after device testing. Provide Low / Balanced / High presets, with safe defaults on first launch.

## UX behavior
- Show current preset and an estimated performance impact label (Low / Medium / High), not fabricated FPS predictions.
- Apply changes immediately when safe; display a confirmation countdown for resolution/display-mode changes.
- Include Apply, Cancel and Restore Defaults.
- Persist settings through Unreal GameUserSettings.
- Do not reset unrelated gameplay or accessibility settings when a graphics preset is selected.
- Warn that some changes may require restarting the game.

## Demo vertical slice

The first presentation build should contain:
1. Main menu and settings screen.
2. A small explorable Nova-Bridge hospital exterior and one interior room.
3. Third-person protagonist movement and camera.
4. One companion prototype following the player.
5. Basic pickup and survival HUD.
6. One hostile encounter with a human enemy placeholder and one infected placeholder.
7. A simple objective and local save checkpoint.

This is a staged prototype target, not a claim that the above content is already implemented. Final assets, animation quality and performance must be tested in Unreal Engine 5.6 on actual PC and Android devices.
