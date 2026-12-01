# The Old Mill Dream — Player Guide

This guide covers installation, controls, system requirements, troubleshooting, and known issues for the Windows build of *The Old Mill Dream*.

## 1. Before you start

The game currently targets Windows desktop and requires a keyboard and mouse.

- Extract the complete release ZIP before playing.
- Keep the executable, `Content`, `Binaries`, `Engine`, and any packaged plugin folders together.
- Do not rename or move individual packaged files.
- The game does not require an online connection for single-player play.
- The submission build does not officially support gamepads.

## 2. Installation

1. Download the Windows ZIP from the game's itch.io page.
2. Right-click the ZIP and choose **Extract All**.
3. Extract it to a normal writable folder, such as:

```text
D:\Games\TheOldMillDream
```

4. If a launcher exists, run:

```text
M50_View_Test.exe
```

If no launcher exists, run:

```text
M50_View_Test\Binaries\Win64\M50_View_Test-Win64-Shipping.exe
```

5. If Windows SmartScreen appears, confirm that the file came from the official game page before choosing to run it.

## 3. Controls

| Input | Action |
| --- | --- |
| `W` `A` `S` `D` | Move |
| Mouse | Look around |
| `Shift` | Sprint while moving |
| `Space` | Jump |
| `Shift` + `Space` | Sprint jump |
| `Tab` | Switch between 3D and top-down projection |
| Mouse wheel | Adjust camera zoom where available |
| Hold left mouse button on a launch-panel piece | Begin dragging the piece |
| Move while holding the button | Position the piece and target a valid track |
| Release the left mouse button over a valid target | Launch the piece |
| Left click while the piece is moving | Stop the piece |
| `X` | Toggle deletion mode |
| Right click an eligible placed piece | Delete it |
| `E` | Confirm or interact when prompted |
| `Space` or `Enter` during dialogue | Advance to the next line |
| On-screen Restart button | Restart the current level |
| On-screen menu button | Return to the main menu |

The tutorial introduces the same actions in a safe environment. If a prompt asks for a different action, follow the on-screen instruction for that level.

## 4. How to play

The basic gameplay loop is:

1. Study the broken route.
2. Identify a track and a suitable place to create a new walkable surface.
3. Drag a component from the launch panel.
4. Release it over a valid track to launch it.
5. Click to stop it at the required position.
6. Switch to the projected view to inspect the route and gaps.
7. Move across the newly connected area.
8. Remove invalid or unnecessary pieces when needed.
9. Reach the exit or memory objective.

Stopping a piece does not automatically guarantee that the route is complete. The piece must finish growing, pass the placement check, and become valid walkable geometry.

The projected view shows the world-space footprint of the architecture. It does not make every visually overlapping object physically connected. Height and collision still matter when returning to the 3D view.

## 5. Dialogue

- Press `Space` or `Enter` to advance dialogue.
- Dialogue placement and interaction are temporarily disabled while a dialogue window is open.
- Use the on-screen controls to continue, restart, or return to the main menu when offered.

## 6. System requirements

The following requirements are provisional until final build profiling is complete.

| Component | Minimum | Recommended |
| --- | --- | --- |
| OS | Windows 10 64-bit | Windows 11 64-bit |
| CPU | 4-core x64 processor | 6-core or better x64 processor |
| RAM | 16 GB | 16 GB or more |
| GPU | DirectX 12 GPU with Shader Model 6 support and 6 GB VRAM | Dedicated DX12 GPU with 8 GB VRAM or more |
| Storage | 8 GB available space | 12 GB available space on an SSD |
| Input | Keyboard and mouse | Keyboard and mouse |
| Display | 1920×1080 recommended | 1920×1080 or higher |

The project enables Lumen, virtual shadows, and ray-tracing-related rendering features. Technical DirectX 12 support alone does not guarantee smooth performance.

## 7. Troubleshooting

### The game does not start

1. Extract the ZIP again using Windows Explorer or 7-Zip.
2. Confirm all packaged folders are present.
3. Run the executable from the original extracted folder structure.
4. Install the Microsoft Visual C++ Redistributable included with the build if one is provided.
5. Update the graphics driver.
6. Try running the launcher and the Shipping executable separately.

### The screen is black or the game closes immediately

- Verify that the GPU supports DirectX 12 and Shader Model 6.
- Update the GPU driver.
- Close overlays, screen-capture tools, and frame-injection software temporarily.
- Restart the computer and try again.

### Performance is low

- Close other GPU-heavy applications.
- Lower the output resolution.
- Run the game on a dedicated GPU rather than integrated graphics.
- Test with Windows Game Mode and hardware-accelerated GPU scheduling disabled if either setting causes instability.

### Text is missing or appears as squares

- Use the complete packaged release, including all font and localization assets.
- Do not remove files from the package.
- Report the level, language, and exact text fragment when filing an issue.

### A level piece cannot be placed

- Move the piece farther from existing geometry.
- Confirm that the target track is highlighted.
- Try a different stop position.
- Switch views to inspect the surrounding collision and available area.
- If the level state appears stuck, use the restart button.

### A prompt or dialogue does not advance

- Try `Space`, then `Enter`.
- Wait for any movement or camera transition to finish.
- If the game remains locked, restart the current level from the on-screen controls.

## 8. Known issues and limitations

- A final end-to-end test of the complete shipping package is still required for this repository state.
- `L_LevelT_08` exists but is not explicitly present in the current `MapsToCook` list. The final packager must verify the level is included and reachable.
- Performance on the minimum specification is provisional.
- Ultrawide, non-16:9, and high-DPI menu layouts may require further adjustment.
- Gamepad input and full input remapping are not part of the tested scope.
- The final build may contain a mixture of English and Chinese text. The game page should list only the languages that are genuinely available and legible.
- Some third-party asset provenance remains unverified. Public distribution should wait until the items marked **Verification required** in `THIRD_PARTY_NOTICES.md` are resolved.

## 9. Reporting a problem

Use the public GitHub repository's **Issues** page. Please include:

- Game version or ZIP filename
- Windows version
- CPU, GPU, RAM, and display resolution
- Map or level name
- Exact action that triggered the problem
- Whether the issue occurs in both the 3D and projected views
- Screenshot or video when possible
- The relevant section of the log, if available

Do not post account credentials, private documents, or personal contact data in a public issue.

## 10. Accessibility notes

- The game currently requires precise mouse movement and timed clicks.
- Mouse sensitivity and controls are not fully remappable in the submission candidate.
- No formal screen-reader or color-blind mode has been verified.
- The projected view is intended to make spatial connections easier to read, but it does not remove the need to understand collision and height in the 3D view.

These limitations should be stated honestly on the game page.
