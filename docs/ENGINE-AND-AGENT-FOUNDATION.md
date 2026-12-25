# Cote — Yars' Revenge Reimagining: Engine and Multi-Agent Foundation

## Mission

Build Cote as a high-quality, original reimagining inspired by the visual ambition of the supplied Yars' Revenge cover art. The intended commercial project has a charitable purpose: revenue is intended to benefit AIDS-related charitable work in Africa and Asia.

This document defines an engineering direction and work boundaries. It does not claim that gameplay, assets, licensing, or donations are complete.

## Ground truth and repository boundaries

- Cote `main` is the product source of truth.
- Engine source of truth: `ljrseals-dev/game-engine-files`, default branch `main`.
- Curated candidate and helper registry: `ljrseals-dev/game-engine-file-links`, default branch `main`.
- Do not copy third-party source or assets merely because a link appears in the catalog.
- Keep each agent's work isolated in a Cote feature branch or a separately reviewed PR. No direct writes to Cote main.
- Do not merge red, missing, stale-head, or unverified CI.

## Engine integration strategy

Use the existing Unrealistic Engine in `game-engine-files` as the initial C++17 engine foundation, not as a claim of Atari Jaguar hardware compatibility.

Mainline capabilities documented by that repository include a deterministic runtime/lifecycle, World/Actor/Component model, renderer interface and software backend, framebuffer/image I/O, 2D rigid-body physics, keyframe/state-machine animation, resource management, scene save/load, input injection, headless host, and editor prototype.

Important limitations documented by the engine:
- CPU/software-rendering path; no GPU backend and no native window.
- HLSL post-process shader is unverified and must not be represented as a working GPU backend.
- Current engine is a prototype and does not claim Unreal Engine parity.

Therefore:
1. First produce a playable, deterministic Cote vertical slice on the existing supported host/headless path.
2. Define renderer, input, audio, asset and platform interfaces so a modern presentation backend can be added without destabilizing the CPU reference path.
3. Treat a real Atari Jaguar port as a separate feasibility target with a pinned toolchain, memory/performance budgets, hardware/emulator acceptance and explicit backend work. Do not label the current engine a Jaguar engine.
4. Do not introduce multiple competing full engines. Use the C++ engine as primary; use web tooling only for asset preview/editor/test support if separately justified.

## Game direction

Original implementation, subject to rights clearance:
- Insect-like Yar protagonist with articulated wings, flight/hover movement and readable animation.
- Distinctive alien fortress/planet environments, layered backgrounds and strong silhouettes.
- Energy shield/defense destruction, projectiles, hazards, enemy patterns and boss encounters.
- Clear start, pause, progression, victory and game-over states.
- Deterministic seeded simulation and replayable input traces.
- Keyboard/controller abstraction and accessible control remapping.
- Original or properly licensed models, textures, audio, fonts and other assets.

Do not copy Atari cover art, logos, game code, music, sprites, names/marks for commercial use without documented rights. Track each asset's creator, source, license/permission, hash and permitted uses.

## Multi-agent helper routing

Use these ljrseals-dev repositories as specialist helpers, subject to a fresh README/source review before execution:

| Helper | Proposed responsibility | Boundary |
|---|---|---|
| `apple-cider` | Conductor, work-order orchestration, evidence ledger, falsification and integration gates | Orchestration only; agents do not self-approve or merge |
| `Coding-agent` | Specialist implementation workers and PR-based coding handoffs | One bounded work order per branch/PR |
| `engine-mcp` | Engine inspection and controlled editor/engine operations | Read-only by default; no unrestricted filesystem or shell authority |
| `Offline-first-agent-pipeline` | Reproducible offline task/data pipeline | No mandatory remote inference or telemetry |
| `sprite-bot` | Sprite-sheet and animation asset prototyping | Generated output is untrusted until reviewed; rights/provenance required |
| `boy-scouts-agent-audit` | Independent change review, risk checks and evidence audit | Must be independent of the implementation agent |

The curated `game-engine-file-links` catalog is the discovery and routing authority for additional candidates. Its catalog approval means evaluation permission only, not dependency approval, license clearance, source import permission, or merge approval.

Potential specialist lanes:
- Engine/runtime and deterministic simulation.
- Character rigging, wing animation and VFX.
- Combat, enemies, hazards and boss behavior.
- Environment/level design and procedural materials.
- Audio/music and accessibility.
- Build, CI, performance and platform feasibility.
- Independent QA, security, provenance and license review.

## Candidate adoption gates

Before adding any external library or agent:
1. Record canonical upstream URL, pinned release/commit and SHA-256 source/archive hash.
2. Inspect complete license, notices, submodules, bundled code, generated assets and model/data terms.
3. Generate an SBOM and scan dependencies.
4. Inspect build scripts, network behavior, telemetry and remote execution.
5. Verify C++17/compiler/platform compatibility and offline behavior.
6. Run Cote-specific tests, benchmarks and rollback checks.
7. Record exact evidence and limitations in the PR.

No unpinned downloads, hidden telemetry, unreviewed scripts, opaque model weights, or automatic dependency installation.

## Initial work orders

### COTE-ENG-01 — Engine contract and integration spike
Map Cote's current gate contract to actual engine APIs. Identify exact files/headers and demonstrate a minimal headless game loop. Fix the existing gate layout contract and add a reproducible CMake target. No false claims of windowed rendering.

### COTE-GAME-01 — Playable combat vertical slice
Implement a single arena with player movement, Yar animation placeholder, enemy/fortress target, projectile/energy interaction, collision, health/lives, win/loss state and deterministic replay. Use original placeholder assets until rights-cleared art exists.

### COTE-ART-01 — Visual asset pipeline
Define model/sprite/texture formats, asset manifests, provenance and import validation. Use Blender and sprite helpers only after their own setup/security review. No cover-art extraction or unlicensed assets.

### COTE-AUDIO-01 — Audio foundation
Define event-driven SFX/music interfaces and a small original/cleared audio test set. Evaluate optional audio libraries only after license and target review.

### COTE-PLATFORM-01 — Jaguar feasibility
Research Jaguar CPU/GPU/audio/memory constraints and supported toolchains from authoritative technical references. Produce a separate feasibility report and minimal hardware/emulator proof plan. Do not block modern host gameplay on an unproven Jaguar port.

### COTE-QA-01 — Independent acceptance
Build from clean checkout; run unit/integration/gameplay/replay tests; capture deterministic gameplay artifacts; report exact commands, outputs, commit SHA and CI run IDs. Fail closed on missing evidence.

## Required acceptance evidence

- Clean configure/build on a documented supported host.
- Unit and integration tests pass at the exact PR head.
- Headless gameplay scenario reaches both win and loss outcomes.
- Identical seed + input trace produces identical state/output hashes.
- Collision, bounds, restart, pause and invalid-input cases covered.
- Rendered gameplay artifact inspected by a human; screenshots/video are not a substitute for tests.
- Performance budgets and frame-time measurements documented.
- Asset provenance/license manifest complete for every shipped asset.
- Independent review and current-head CI green before merge.

## Charitable and commercial release governance

The intended charitable beneficiary is AIDS-related work in Africa and Asia. Before any public sale:
- Select and verify recipient organizations and legal fundraising arrangement.
- Publish the exact gross/net revenue basis and percentage or amount donated.
- Document platform fees, taxes, refunds, payment processor fees and donation schedule.
- Publish periodic donation receipts/reporting.
- Do not imply endorsement by any charity without written permission.

## IP and naming gate

This is a fan-inspired project until commercial rights are established. Atari/Yars' Revenge marks, characters, code, artwork, music and other protected elements require appropriate authorization for commercial exploitation. Maintain an IP/asset rights register and use original names/art/audio where permission is absent. No commercial launch claim until reviewed.

## Evidence status at foundation creation

- Cote main base: `4de86bbc74e9834bfbced858fa98276afe078455`.
- Engine repository mainline reviewed at `0199c71d0f620583e7d008612c5dce312208aaec`.
- Engine PR #35 is explicitly described as a texture/raster foundation, not a playable game; its remaining gameplay integration is not assumed complete.
- Engine PRs #35, #36 and #37 were observed open and draft at review time; their status must be refreshed before depending on them.
- This document is an architecture/work-order foundation only. No engine dependency has been vendored; no game implementation, build, test, Jaguar port, rights clearance, or donation has been completed by this commit.


## Approved gameplay camera reference

The user approved the slanted overhead/isometric diagonal composition generated as the Cote visual target. Treat this as the primary camera-direction reference for the first playable scene, not as an existing game screenshot or an exact final asset.

Camera and composition requirements:
- Elevated overhead/isometric perspective, not a flat side view and not a straight-down orthographic map.
- Strong diagonal battlefield axis running from the lower-left foreground toward the upper-right objective.
- Player craft starts/readably occupies the lower-left foreground; fortress/core and primary mission objective sit toward the upper-right distance.
- Maintain enough camera pitch to show terrain height, cliffs, platforms, towers and fortress structure while keeping projectile paths and enemy silhouettes readable.
- Use a stable gameplay camera with bounded follow/lead behavior; avoid cinematic camera motion that harms aiming or navigation.
- Keep HUD fixed in screen space and clear of the player, combat lanes and objective.
- Compose combat readability first: distinguish friendly craft, hostile drones, hostile projectiles, friendly weapons, hazards and destructible targets by shape, motion and color—not color alone.
- Build the first arena to support this camera framing; do not fake perspective by rotating a flat HUD or background image.

Acceptance checks:
1. Player remains visible in the lower-left gameplay region during ordinary movement.
2. Fortress/objective remains legible in the upper-right region and can be approached without camera disorientation.
3. Diagonal movement, targeting, collision and projectile trajectories are tested in world coordinates, independent of screen projection.
4. Camera follow, edge clamping, screen-to-world input mapping and HUD safe areas have automated tests.
5. Capture a real engine-rendered screenshot/video from the playable build and compare it with the approved composition. An AI-generated concept image is reference only, not proof of implementation.

The generated concept image is not committed as a game asset. Recreate the scene with original or rights-cleared assets and record their provenance.
