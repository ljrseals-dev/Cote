# Cote Mission 1-1 — Desktop Playtest Record

This checklist is for a real interactive desktop session. A headless CI pass or generated PNG is not a human playthrough.

## Session metadata

- Build/commit SHA:
- OS and version:
- SDL2 version:
- Display resolution / scaling:
- Controller model (or keyboard):
- Audio output device:
- Tester:
- Date/time:
- Result: NOT RUN

## Launch and presentation

- [ ] Application opens without a crash.
- [ ] Title screen appears and all text is readable.
- [ ] Enter opens the mission briefing.
- [ ] Briefing explains the mission objectives and controls.
- [ ] Enter starts Mission 1-1.
- [ ] Window resize preserves the full logical presentation without clipping.
- [ ] F11 enters and exits fullscreen.
- [ ] Losing window focus automatically pauses gameplay; returning does not silently resume.
- [ ] Escape behavior is correct on title, briefing, gameplay and pause screens.

## Gameplay

- [ ] WASD movement works in all eight directions.
- [ ] Arrow-key movement works in all eight directions.
- [ ] Player remains inside world boundaries.
- [ ] Primary weapon fires and respects its cooldown.
- [ ] Holding C charges energy; releasing C launches the charged attack.
- [ ] Patrol, pursuit, interceptor and elite enemies behave distinctly.
- [ ] Enemy projectiles can damage the player.
- [ ] Player damage feedback and temporary invulnerability are visible.
- [ ] Lost lives respawn the player; final lost life ends the mission.
- [ ] All hostile drones can be destroyed.
- [ ] All three defensive installations can be destroyed.
- [ ] Fortress core remains shielded until the required defenses are cleared.
- [ ] Fortress boss visibly transitions through three damage stages.
- [ ] Boss warning telegraph is readable before each attack.
- [ ] Fan, radial and aimed-spread boss attack patterns are distinguishable and avoidable.
- [ ] Core vulnerability windows are visible; shielded core rejects damage between windows.
- [ ] Core can be damaged and destroyed through normal controls.
- [ ] Final boss destruction burst and victory transition play correctly.
- [ ] Victory screen appears after core destruction.
- [ ] Defeat screen appears after the final life is lost.
- [ ] Pause freezes simulation; resume continues it.
- [ ] Restart resets the mission.
- [ ] Return-to-title navigation works.

## Controller and audio

- [ ] Controller left stick moves the ship.
- [ ] Controller A fires.
- [ ] Controller X charges.
- [ ] Controller Start pauses/resumes and advances front-end screens.
- [ ] Controller connected after launch is discovered.
- [ ] Active controller removal is handled without a crash; another connected controller can be selected.
- [ ] Native audio device initializes without blocking gameplay.
- [ ] Primary, charged, enemy, damage, destruction, boss warning/attack/stage and result cues are audible.
- [ ] No sustained audio queue buildup, clipping or disruptive latency.
- [ ] Background music status is recorded (currently not implemented).

## Evidence

Attach or link:
- [ ] Title screen screenshot.
- [ ] Mission briefing screenshot.
- [ ] Active gameplay/HUD screenshot.
- [ ] Fortress core exposed screenshot.
- [ ] Victory screenshot.
- [ ] Defeat screenshot.
- [ ] Short gameplay recording or reviewer notes.
- [ ] Audio device and audible-cue observations.
- [ ] Any defects with reproduction steps.

## Sign-off

- Human completed the full mission: NOT VERIFIED
- Human intentionally reached defeat: NOT VERIFIED
- Keyboard and controller coverage: NOT VERIFIED
- Audio playback: NOT VERIFIED
- Outstanding defects:
- Tester sign-off:
