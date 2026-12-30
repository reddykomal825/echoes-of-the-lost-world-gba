# ECHOES OF THE LOST WORLD: THE LAST MEMORY

An original, offline, single-player Game Boy Advance fantasy adventure RPG.

## Target

- Hardware: Nintendo Game Boy Advance
- Resolution: 240 x 160
- Build: C++17 with devkitARM
- Output: `echoes.gba`
- Controls: D-pad, A, B, START
- Runtime: fully offline

## Current prototype

This first milestone is a hardware-level GBA rendering and input prototype:

- Mode 3 graphics at native GBA resolution
- Title screen
- First Whispering Forest scene
- Basic player movement
- Placeholder character and NPC
- Memory Echo toggle (B)
- Interaction indicator (A)
- Return to title (START)

The art and interaction UI are deliberately placeholders. The next milestones replace them with proper tilemaps, sprite animation, dialogue, collision maps, combat and persistent save data.

## Build

The project uses devkitARM and the devkitPro GBA tools:

```sh
make
```

The output is `echoes.gba`.

## Android-only workflow

Push changes to GitHub or run the **Build GBA ROM** workflow manually from the Actions tab. Download the generated artifact and open the ROM in a GBA emulator such as RetroArch with its mGBA core.

## Controls

| Button | Action |
|---|---|
| D-pad | Move Aren |
| A | Toggle interaction hint (prototype) |
| B | Toggle Memory Echo |
| START | Return to title |

## Story

Aren, a young adventurer who can hear memories hidden inside objects, discovers a pendant tied to his missing father. His journey begins in Eldoria and leads toward seven lost kingdoms and the truth behind the Forgotten King.

All characters, art, music and story content will be original to this project.
