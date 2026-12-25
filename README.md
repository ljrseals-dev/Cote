# Cote — Mission 1-1: The Alien Fortress

An original science-fiction arcade action prototype inspired by classic fortress-assault shooters. It does not reproduce Atari assets, code, music or trademarks.

## Vertical slice
- Deterministic fixed-tick movement and world bounds.
- Eight-direction acceleration/deceleration, patrol/pursuit/interceptor/elite enemies, enemy fire, projectiles, collision, shields/lives and score.
- Three destructible defensive installations; fortress core remains locked until all hostile units and installations are destroyed.
- Charged energy attack, deterministic wing animation, screen-space HUD, pause/resume, victory/defeat and restart.
- Deterministic audio-event interface/test backend; native device playback and original audio assets are not yet integrated.
- Elevated diagonal battlefield rendered by the pinned CPU software 3D renderer from `ljrseals-dev/game-engine-files`.
- Gameplay acceptance executable and PNG screenshot capture.
- Terminal controls: W/A/S/D move, F fire, C charge, P pause, R restart, Q quit.

This is an early playable slice, not a finished commercial game. Native window/input/audio integration remains future work.

## Build
```sh
git clone https://github.com/ljrseals-dev/Cote.git
git clone https://github.com/ljrseals-dev/game-engine-files.git
cd Cote
cmake -S . -B build -DCOTE_ENGINE_INCLUDE_DIR=../game-engine-files/include
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/cote
./build/cote --screenshot mission-1-1.png
```
CI pins the engine to `0199c71d0f620583e7d008612c5dce312208aaec`. CPU/software rendering only; no GPU or Atari Jaguar compatibility claim.

## Rights and charitable release gate
Production art, audio, names and code must be original or documented as cleared. Atari marks, artwork, code and music require authorization before commercial use. No rights clearance or charitable arrangement is claimed complete. Before release, publish beneficiary organizations, donation basis/percentage, payment schedule and independently reviewable proceeds reports. The intended charitable purpose is AIDS-related work in Africa and Asia.
