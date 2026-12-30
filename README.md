# ECHOES OF THE LOST WORLD: THE LAST MEMORY

An original offline, single-player Game Boy Advance fantasy adventure RPG.

## Target

- Hardware: Nintendo Game Boy Advance
- Resolution: 240 x 160
- Build: C++17 with devkitARM
- Output: `echoes.gba`
- Runtime: fully offline

## Playable milestone: Whispering Forest

The project now contains a first playable RPG slice rather than only a title and movement demo:

- Native GBA Mode 3 rendering and a bitmap font
- Title screen and the Whispering Forest scene
- Player movement with basic world boundaries
- Elder Rowan NPC with a short multi-page dialogue
- Ancient shrine that can be activated
- Memory Echo ability with temporary visual reveal
- A slime enemy that approaches Aren
- Hold R near the slime to attack; defeat it to gain experience
- Health display, damage and respawn
- Crystal and experience indicators

This is still an early prototype. The next milestones are proper tile/sprite art, map transitions, inventory, more enemies, quest tracking, persistent SRAM save/load, the seven kingdoms, boss encounters and the three story endings.

## Controls

| Button | Action |
|---|---|
| D-pad | Move Aren |
| A near Elder Rowan | Advance dialogue |
| A near the shrine | Awaken the memory shrine |
| B | Toggle Memory Echo |
| Hold R near the slime | Attack |
| START | Return to title |

## Build

The project uses devkitARM and the devkitPro GBA tools:

```sh
make
```

The output is `echoes.gba`.

## Android-only workflow

Push changes to GitHub or run **Build GBA ROM** from the Actions tab. Download the generated artifact, extract `echoes.gba`, and open it in a GBA emulator such as RetroArch with its mGBA core.

## Story premise

Aren, a young adventurer who can hear memories hidden inside objects, discovers a pendant tied to his missing father. His journey begins in Eldoria and leads toward seven lost kingdoms and the truth behind the Forgotten King.

All characters, art, music and story content are original to this project.
