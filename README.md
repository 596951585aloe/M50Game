# The Old Mill Dream

**A short single-player spatial puzzle-adventure made for GitHub Game Off 2026.**

> **Theme:** SHIFT
>
> **Engine:** Unreal Engine 5.8
>
> **Platform:** Windows 10/11, 64-bit
>
> **Status:** Game Off submission candidate

## Overview

*The Old Mill Dream* follows a future visitor who enters a robot's body and connects to the fictionalized Chunming Woolen Mill in Shanghai in 1999. Guided by a voice speaking through an old factory radio, the player crosses broken industrial spaces, changes how the architecture can be read, and uncovers memories tied to work, family, and a place on the edge of change.

The game combines third-person environmental movement with two ways of understanding space. In the three-dimensional view, physical height, collision, and real gaps matter. In the projected top-down view, the playable route is calculated from the world-space footprints of buildings and placed pieces. Building components can be dragged from the launch panel, sent across a track, stopped in flight, and converted into walkable geometry.

The project is set in an abstracted industrial environment inspired by M50 and Shanghai's textile-industry history. It is a fictional story, not a documentary reconstruction or a surveyed restoration of a specific historical site.

## Game Off 2026 — SHIFT

SHIFT operates at three levels:

1. **The view shifts** between a three-dimensional perspective and a top-down projection.
2. **The route shifts** as players launch, stop, place, or remove modular building pieces.
3. **The meaning of the place shifts** as the player moves between the industrial past and a future memory-access system.

The core interaction is built around changing perspective and changing the available path rather than treating SHIFT only as a narrative label.

## Features

- A short, linear, single-player campaign
- Third-person environmental movement with sprinting and jumping
- A top-down projection mode that computes traversal from building footprints
- Draggable and launchable building components
- Stop, placement, deletion, and route-reconstruction interactions
- Tutorial prompts tied to actual gameplay events
- Contextual dialogue and subtitles
- Industrial architecture with stylized lighting and post-processing
- A finale that asks the player to place recovered memories

## Download and run

1. Download the Windows release ZIP from the itch.io page.
2. Extract the **entire ZIP** to a writable local folder.
3. Keep the executable and its folders together.
4. Run:

```text
M50_View_Test\Binaries\Win64\M50_View_Test-Win64-Shipping.exe
```

Some packaged releases expose a launcher named `M50_View_Test.exe` one level above. If present, use the launcher; otherwise use the Shipping executable above.

Do not run the game directly from inside the ZIP archive.

See [PLAYER_GUIDE.md](PLAYER_GUIDE.md) for controls, system requirements, troubleshooting, and known issues.

## Controls

| Input | Action |
| --- | --- |
| `W` `A` `S` `D` | Move |
 |  |
| `Shift` | Sprint while moving |
| `Space` | Jump |
| `Shift` + `Space` | Sprint jump |
| `Tab` | Switch between the 3D view and top-down projection |
| Mouse wheel | Adjust camera zoom where enabled |
| Hold left mouse button on a launch-panel piece | Drag the piece toward the scene |
| Release left mouse button over a valid track | Launch the piece |
| Left click while a piece is flying | Stop the piece |
| `X` | Toggle deletion mode |
| Right click an eligible placed piece | Delete it |
 |
| `Space` or `Enter` during dialogue | Advance dialogue |
| On-screen buttons | Restart, return to the menu, or continue |

The controls can vary slightly by level. When an objective requires a specific input, follow the on-screen tutorial.

## Opening and building the project

### Requirements

- Unreal Engine **5.8**
- Windows 10/11 64-bit
- Visual Studio with the Unreal Engine C++ toolchain for rebuilding the included plugins
- Git

### Steps

1. Clone or download this repository.
2. Open `M50_View_Test/M50_View_Test.uproject`.
3. Allow Unreal Engine to rebuild the included C++ plugins.
4. Open the main menu map:

```text
Content/Art/Maps/L_00_Mainmenu.umap
```

5. Use **Play** in the editor or package a Windows Shipping build.

Plugin source is included under:

- `M50_View_Test/Plugins/M50LauncherPresentation`
- `M50_View_Test/Plugins/M50RadarRuntime`

The project also enables Epic editor and gameplay plugins. See `M50_View_Test/M50_View_Test.uproject` for the authoritative plugin list.

## System requirements

These requirements are provisional until the final shipping build has been profiled on representative hardware.

| | Minimum | Recommended |
| --- | --- | --- |
| OS | Windows 10 64-bit | Windows 11 64-bit |
| Processor | 4-core x64 CPU | 6-core or better x64 CPU |
| Memory | 16 GB RAM | 16 GB RAM or more |
| Graphics | DirectX 12 GPU with Shader Model 6 support; 6 GB VRAM | Dedicated DX12 GPU with 8 GB VRAM or more |
| Storage | 8 GB available space | 12 GB available space on an SSD |
| Input | Keyboard and mouse | Keyboard and mouse |
| Network | Not required for single-player play | Not required |

The project uses Lumen, virtual shadows, DX12, Shader Model 6, and ray-tracing-related settings. Integrated graphics and older GPUs may run at low frame rates even when they technically support DirectX 12.

Gamepads are not officially supported or tested for the submission build.

## Known issues

The following items are known or still require final release verification:

- The repository contains the complete workflow across eight level maps, but a final packaged build has not yet been fully play-tested end to end in this repository state.
- `L_LevelT_08` is present as a map, but it is not explicitly listed in the current `MapsToCook` entries. The level must be checked in a Shipping package and added to the cook list if necessary.
- Performance has not been benchmarked across the full minimum/recommended hardware matrix.
- Ultrawide, non-16:9, and high-DPI layouts may need additional testing.
- Controller and remapping support are not part of the current tested scope.
- The final language mix may include English interface text and Chinese context or subtitle text; the submitted build should describe only the languages that are actually present and readable.
- Some third-party audio, font, and model provenance is not fully documented in the repository. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and resolve every item marked **Verification required** before public distribution.

For player-facing workarounds, see [PLAYER_GUIDE.md](PLAYER_GUIDE.md).

## Team
- **Pan Junjie** — Environment modeling and materials; voice-source preparation
- **Lu Huiqian** — Unreal Engine implementation, Blueprint systems, level integration, collision, lighting, UI wiring, packaging, and submission workflow
- **Lei Zonghan** — UI art, sprites, worldbuilding and narrative organization, subtitles, and tutorial audio sourcing

Worldbuilding, writing, testing, and production were collaborative.

Public GitHub contributors:
- Pan Junjie: [`Gold_Dust_Plant`](https://github.com/Gold_Dust_Plant)
- Lu Huiqian: [`596951585aloe`](https://github.com/596951585aloe)

See [TEAM.md](TEAM.md) for detailed roles and contact information.

## AI and tools

Development used Unreal Engine 5.8, Blender, Figma-based UI source material, Unreal Editor tooling, and AI-assisted development tools including OpenAI Codex, Tripo, and Deepseek. AI was used in the development workflow, not as an in-game AI system. Full disclosure is available in [AI_USAGE.md](AI_USAGE.md).

## License and third-party assets

Original project material is released under the MIT License in [LICENSE](LICENSE).

The MIT License does not replace or override the licenses of Unreal Engine, Epic template content, fonts, audio, textures, meshes, plugins, or other third-party material.

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for the asset and acknowledgment inventory.

## Historical and creative note

The story is inspired by industrial architecture, textile labor, and the transformation of M50. Chunming Woolen Mill, the characters, dialogue, memory-access technology, specific events, and the final loom sequence are fictionalized for the game. The project does not claim to reproduce an exact historical day, a surveyed reconstruction of M50, or the private testimony of real workers.

## GitHub Game Off

- Jam: <https://itch.io/jam/game-off-2026>
- Theme announcement: <https://github.blog/open-source/gaming/game-off-2026-the-theme-is-shift/>

*Thank you for playing.*

