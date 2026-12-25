# Cote — The Alien Fortress Campaign

An original science-fiction arcade action prototype inspired by classic fortress-assault shooters. It does not reproduce Atari assets, code, music or trademarks.

## Five-mission campaign
- Five distinct playable mission configurations with increasing enemy counts, enemy health, turret density, projectile pressure, boss health and boss attack cadence.
- Mission-specific hostile formations: patrol, pursuit, interceptor and elite enemies are recombined across five environments, with distinct defense-grid layouts.
- Campaign score persists between mission transitions; mission restart resets the current encounter while preserving campaign score. New Campaign resets the run.
- Versioned campaign save/resume records the current mission, campaign score, lives, hull and energy; loading restarts that mission from its beginning. F5 saves and F9 resumes from the save file.
- Victory advances to the next mission briefing and flight manual; the fifth boss victory reaches original Black Swan Studios credits. Defeat permits retry; credits return to the main menu.
- Distinct environment palettes, mission-numbered briefings, final-campaign victory presentation and mission/boss screenshot gallery.
- Deterministic fixed-tick movement and world bounds.
- Eight-direction acceleration/deceleration, patrol/pursuit/interceptor/elite enemies, enemy fire, projectiles, collision, shields/lives and score.
- Three destructible defensive installations; the fortress boss remains shielded until all hostile units and installations are destroyed.
- Five named boss identities — Fortress Warden, Ashen Sentinel, Orbital Executor, Void Reaver and Citadel Overlord — with mission-specific attack-pattern ordering, fan/radial/aimed/cross/spiral volleys, vulnerability windows, telegraphs, scaling cadence and damage stages.
- Charged energy attack, deterministic wing animation, readable HUD, Black Swan Studios introduction, original Jaguar-inspired geometric transition, COTE title, four-scene opening cinematic, navigable main menu, complete flight manual, mission briefing, pause overlay, victory/defeat screens, restart and return-to-title navigation.
- Resizable high-DPI window with a 1280×720 logical presentation and F11 fullscreen toggle.
- SDL2 queued-audio backend synthesizes original short sound effects and original looping cinematic, menu, gameplay, victory and defeat score arrangements when an audio device is available; audio failure is non-fatal.
- Deterministic audio-event interface/test backend plus native SDL2 procedural sound effects and generated looping score. Music generation is automated-tested; physical audio output remains a human hardware check.
- Elevated diagonal battlefield rendered by the pinned CPU software 3D renderer from `ljrseals-dev/game-engine-files`.
- Gameplay acceptance executable, deterministic end-to-end playthrough mode, and PNG screenshot capture. `--acceptance-playthrough` drives the production front-end dispatcher and simulation with repeatable pilot inputs to complete all five bosses, exercise normal defeat, verify restart/progression and compare deterministic replay.
- Opening flow: BLACK SWAN STUDIOS → original console-inspired transition → COTE title → opening cinematic → main menu → instructions → mission briefing → five-mission campaign. The cinematic can be skipped and replayed; mission restart does not replay the opening.
- Controls: Enter confirms; arrows/WASD navigate menus; WASD/arrows move; Space/F fire; hold C to charge and release to launch; P pauses/resumes; R restarts; Q returns to title from pause; F11 toggles fullscreen; F5 saves campaign progress; F9 resumes the saved mission; Esc backs out, pauses, skips the cinematic or quits from title. Controller: left stick moves, D-pad navigates menus, A fires/confirms, X charges, Start advances opening screens/confirms/pauses, and B backs out or skips the cinematic.

This is an actively developed arcade campaign implementation, not a finished commercial release. The opening, effects and looping score use original procedural SDL artwork and synthesized audio; it is Jaguar-inspired, not an Atari product or compatibility claim. Human hardware-controller verification, audible-output testing and independent desktop playtesting remain outstanding.

## Linux desktop release package
The CI push workflow creates a Linux x86-64 tarball containing the executable,
launch/dependency instructions, README and human playtest checklist. It publishes
SHA-256 checksums for the executable and archive. SDL2 is a system runtime
dependency and is not statically bundled. The package is a CI artifact, not an
installer or a claim of cross-platform support. Run `./cote --version` to display
the application version and source revision embedded at build time.

## Build
```sh
git clone https://github.com/ljrseals-dev/Cote.git
git clone https://github.com/ljrseals-dev/game-engine-files.git
cd Cote
cmake -S . -B build -DCOTE_ENGINE_INCLUDE_DIR=../game-engine-files/include
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/cote --version
./build/cote --acceptance-playthrough
./build/cote
./build/cote --screenshot mission-1-1.png
./build/cote --screenshot-gallery screenshots
```
CI pins the engine to `0199c71d0f620583e7d008612c5dce312208aaec`. CPU/software rendering only; no GPU or Atari Jaguar compatibility claim.

## Runtime presentation and audio
The interactive SDL2 window uses a logical 1280×720 canvas that scales with resizable/high-DPI windows; F11 toggles desktop fullscreen. UI text is drawn with an included compact bitmap font and requires no external font assets. Studio and console-transition identification cues plus original looping cinematic, menu, gameplay and result score are synthesized as PCM and queued through SDL2 audio. Gameplay events add original firing, enemy, impact, boss and result effects. The queue is bounded and reset on screen transitions; audio initialization failure is non-fatal. Music generation has deterministic automated coverage, but audible hardware output is NOT RUN. There is no in-game volume slider; system/device volume controls output level.

## Verification status
The latest CI workflow is the authority for compile/test status. Automated headless tests cover deterministic movement, weapons, enemy behaviors, fortress progression, five distinct boss identities and attack profiles, campaign save/resume validation, boss telegraph/attack/vulnerability/damage-stage behavior, victory/defeat, audio events and particles. `--acceptance-playthrough` additionally runs the shared production front-end dispatcher and scripted deterministic player inputs through the real simulation to complete all five boss encounters, reach defeat through ordinary hostile simulation, verify mission transitions and save/resume, and compare replay results. Screenshot capture includes the software-rendered combat effects. Automated tests now exercise the shared keyboard/controller front-end dispatcher and deterministic original music PCM generation. Neither proves that a human has completed the desktop mission. Controller hardware, native audible output, window/fullscreen behavior on multiple platforms and a complete human playthrough must still be recorded separately.

## Rights and charitable release gate
Production art, audio, names and code must be original or documented as cleared. Atari marks, artwork, code and music require authorization before commercial use. No rights clearance or charitable arrangement is claimed complete. Before release, publish beneficiary organizations, donation basis/percentage, payment schedule and independently reviewable proceeds reports. The intended charitable purpose is AIDS-related work in Africa and Asia.
