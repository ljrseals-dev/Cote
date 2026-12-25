# Cote Five-Mission Campaign — Desktop Playtest Record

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
- [ ] Black Swan Studios emblem and studio sound logo appear with fade.
- [ ] Console-era geometric transition appears; no official Atari branding is used.
- [ ] COTE title and original science-fiction subtitle are readable.
- [ ] Enter starts the opening cinematic; automatic completion reaches the main menu.
- [ ] Cinematic captions explain the fortress, pilot, defenses and escape objective.
- [ ] Original cinematic score plays continuously and transitions cleanly to menu music.
- [ ] Enter, Space or Escape skips the cinematic; replay works from the main menu.
- [ ] Main-menu keyboard/controller navigation and selection are clear; synthesized navigation cues and original menu music play.
- [ ] Instructions screen lists the actual keyboard/controller mappings and mission objectives.
- [ ] Mission briefing is shown before Mission 1-1; instructions can be replayed from the menu.
- [ ] Mission restart does not replay the studio intro or cinematic.
- [ ] Window resize preserves the full logical presentation without clipping.
- [ ] F11 enters and exits fullscreen.
- [ ] Losing window focus automatically pauses gameplay; returning does not silently resume.
- [ ] Escape behavior is correct on studio intro, console intro, title, cinematic, menu, instructions, briefing, gameplay and pause screens.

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

## Five-mission campaign
- [ ] New Campaign starts Mission 1 with a clean score and three lives.
- [ ] Mission 1 briefing, environment, enemy formation and boss encounter are playable.
- [ ] Mission 2 uses its distinct Ashen Defense Grid palette and enemy/defense formation.
- [ ] Mission 3 uses its distinct Orbital Ruins palette and enemy/defense formation.
- [ ] Mission 4 uses its distinct Void Intercept palette and enemy/defense formation.
- [ ] Mission 5 uses its distinct Citadel palette, highest encounter density and final boss difficulty.
- [ ] Mission 1 boss is identified as Fortress Warden and uses its fan/radial attack profile.
- [ ] Mission 2 boss is identified as Ashen Sentinel and begins with its radial profile.
- [ ] Mission 3 boss is identified as Orbital Executor and begins with its aimed-spread profile.
- [ ] Mission 4 boss is identified as Void Reaver and begins with its cross-volley profile.
- [ ] Mission 5 final boss is identified as Citadel Overlord and begins with its rotating spiral volley.
- [ ] Every mission requires clearing its own drones and defensive installations before its boss core becomes vulnerable.
- [ ] Every boss has readable telegraphs, attack patterns, vulnerability windows and damage stages.
- [ ] Mission victory advances to the next briefing without resetting campaign score.
- [ ] Current-mission restart resets the encounter while preserving campaign score.
- [ ] F5 writes a versioned campaign save containing mission, score, lives, hull and energy.
- [ ] F9 resumes the saved mission from its beginning and restores saved campaign/pilot values.
- [ ] Invalid or unsupported save files are rejected without corrupting the current run.
- [ ] Fifth mission victory displays CAMPAIGN COMPLETE and reaches original credits.
- [ ] Credits return to the main menu; New Campaign resets progression.
- [ ] Defeat and retry work on missions 1 through 5.

## Controller and audio

- [ ] Controller left stick moves the ship.
- [ ] Controller A fires.
- [ ] Controller X charges.
- [ ] Controller Start advances studio/console/title screens; D-pad navigates the main menu; A or Start confirms; B backs out or skips the cinematic.
- [ ] Controller Start pauses/resumes and advances front-end screens.
- [ ] Controller connected after launch is discovered.
- [ ] Active controller removal is handled without a crash; another connected controller can be selected.
- [ ] Native audio device initializes without blocking gameplay.
- [ ] Primary, charged, enemy, damage, destruction, boss warning/attack/stage and result cues are audible.
- [ ] Original gameplay score loops without gaps, clipping or queue buildup.
- [ ] Victory and defeat score arrangements switch correctly.
- [ ] No sustained audio queue buildup, clipping or disruptive latency.
- [ ] Original music is audible on the selected device; OS/device volume behavior is acceptable (no in-game volume slider).

## Evidence

Attach or link:
- [ ] Black Swan Studios intro screenshot.
- [ ] Console transition screenshot.
- [ ] COTE title screenshot.
- [ ] Opening cinematic screenshot.
- [ ] Main menu screenshot.
- [ ] Instructions screenshot.
- [ ] Mission briefing screenshot.
- [ ] Active gameplay/HUD screenshot.
- [ ] Fortress core exposed screenshot.
- [ ] Victory screenshot.
- [ ] Defeat screenshot.
- [ ] Short gameplay recording or reviewer notes.
- [ ] Audio device and audible-cue observations.
- [ ] Any defects with reproduction steps.

## Sign-off

- Human completed the full campaign: NOT VERIFIED
- Human intentionally reached defeat: NOT VERIFIED
- Keyboard and controller coverage: NOT VERIFIED
- Audio playback: NOT VERIFIED
- Outstanding defects:
- Tester sign-off:
