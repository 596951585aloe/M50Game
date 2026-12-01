# Third-Party Assets, Credits, and Acknowledgments

This file records third-party engines, code, fonts, audio, models, and research references used by or associated with *The Old Mill Dream*.

The project-level MIT License in `LICENSE` does not apply to third-party material. Each third-party item remains subject to its own license.

> **Release note:** Items marked **Verification required** must be checked against their original download or purchase records before the repository and Windows build are made public. A file being present in the local workspace is not proof that it may be redistributed as source.

## 1. Engine and template material

| Item | Owner / provider | Use | License / status |
| --- | --- | --- | --- |
| Unreal Engine 5.8 | Epic Games | Engine runtime, editor, rendering, audio, UMG, Blueprints, packaging | Unreal Engine EULA. Not covered by this project's MIT License. |
| Unreal Engine Third Person template | Epic Games | Base character, animation, input, and project scaffolding | Unreal Engine EULA and applicable Epic content terms. |
| Unreal Engine Mannequins and animation content | Epic Games | Character model, rig, and animation foundation | Unreal Engine EULA and applicable Epic content terms. |

Users of the source project must obtain and comply with their own Unreal Engine license.

## 2. Third-party code and materials

### UE5 Pixel Perfect

| Field | Details |
| --- | --- |
| Creator | TheJinxedArtist |
| Material | UEPixelPerfect post-process and surface materials |
| Project path | `M50_View_Test/Content/Graphics/UEPixelPerfect` |
| License | MIT |
| Local source record | `03_作业三/Game Source/UE5-Pixel-Perfect-main/UE5-Pixel-Perfect-main` |
| Status | Verified from the local MIT license file |

### KuwaharaUE5

KuwaharaUE5 was reviewed during visual research but no Kuwahara content was found in the active game's `Content` tree during the final documentation audit. It is therefore not listed as a shipped dependency.

If Kuwahara materials are later imported into the submission, add:

```text
KuwaharaUE5 — Idrees Mustafa Aziz — MIT License
```

## 3. Project-created content

These items are original project work or project-owned preparation unless a separate third-party source is later identified.

| Category | Description | Project author / maintainer |
| --- | --- | --- |
| Blueprint and gameplay systems | Traversal, projection, launch, placement, deletion, tutorial, objective, dialogue, menu, HUD, and transition logic | Lu (陆) and team |
| Custom plugins | `M50LauncherPresentation`, `M50RadarRuntime` | The Old Mill Dream Team |
| Level assembly | `L_LevelT_01` through `L_LevelT_08`, menu, tutorial, and supporting maps | Team |
| Modular industrial building set | 41 FBX/GLB modules, shared materials, and PBR textures | Prepared by Pan (潘) and integrated by the team |
| English UI sprite pack | Menu, tutorial, HUD, dialogue, and marker sprites derived from the team's UI layouts | Lei (雷) and team |
| Dialogue and narrative | Opening, subtitle text, ending dialogue, and worldbuilding | Lei (雷), Lu (陆), Pan (潘), and team |
| Lighting, material instances, post-processing configuration | In-engine visual treatment | Lu (陆), Pan (潘), and team |

### Model-source verification

The project's model manifest documents 41 building pieces, 26 named materials, and 78 textures under the modular building set. The repository records the preparation and re-import process but does not include a purchase invoice or an external provider page for every underlying mesh.

**Verification required:** if any building, environment, character, foliage, or prop asset was purchased, commissioned, downloaded, or generated through an external service, add the creator, source, license, and modification record here before public release.

## 4. Fonts and typography

The following typefaces appear in UI source documentation or imported font assets.

| Typeface | Provider / attribution | Project use | Status |
| --- | --- | --- | --- |
| Alibaba Health Font 2.0 CN | Alibaba Health / Alibaba Group | Dialogue, tutorial, HUD, and interface typography | Verification required: retain the official license terms and confirm redistribution in a public UE project. |
| Alimama ShuHeiTi | Alibaba / Alimama | UI source mockups and sprite preparation | Verification required: confirm the font-specific license and whether the font itself may be redistributed. |
| zcyonglanlan / 字潮慵懒懒 ZC0005 | Zichao / provider naming must be reconciled | Titles and selected interface text | Verification required: the repository contains the imported font but not a complete provider and license record. |

The English UI sprite README states that some text is rasterized into PNG images while other text uses the imported typefaces. Rasterizing a font does not automatically remove the font license's attribution or redistribution requirements.

Before public release:

1. Keep the original font license files.
2. Confirm whether the font file may be distributed in the public repository.
3. If not, replace it with a clearly redistributable font or remove the raw font asset from the public repository.
4. Keep all required font attribution in this file and on the itch.io page.

## 5. Audio

No standalone voice-over files were found in `Content/Art/Audio` during the final documentation audit. If voice files or synthesized speech are added through Sound Banks, MetaSounds, embedded media, or another location, they must be added here.

### Mixkit

The following imported assets are identified by their Mixkit filenames:

- `mixkit-alien-radio-frequency-connection-2550`
- `mixkit-radio-waves-glitch-white-noise-1041`
- `mixkit-static-radio-noise-sound-2559`
- `mixkit-silly-pop-cluster-2359`

Provider: Mixkit / Envato  
Project use: radio distortion, interface feedback, and ambient character sounds  
Status: **Verification required** — record the exact original item URLs and the license version applicable at download time.

### SoundBible

| Asset | Identified source | Project use | Status |
| --- | --- | --- | --- |
| `Cartoon_Walking-SoundBible_com-2130722123` | SoundBible, identified by filename | Character movement/footstep candidate or imported sound | Verification required: confirm the individual author and license before public release. |

### RogueWaves Kawaii UI 2

Several menu, popup, notification, movement, and button assets retain the naming pattern:

```text
*_RogueWaves_KawaiiUI2_*
```

Project examples include:

- `SW_UI_Click_01`
- `SW_UI_Hover_01`
- `UIAlert_Error_warning_alert_invalid_cute_RogueWaves_KawaiiUI2_*`
- `UIAlert_Notification_complete_cute_RogueWaves_KawaiiUI2_*`
- `UIMvmt_Close_hide_shut_window_app_popup_cute_RogueWaves_KawaiiUI2_*`
- `UIMvmt_Settings_preferences_menu_open_cute_RogueWaves_KawaiiUI2_*`

Provider: RogueWaves  
Project use: interface clicks, notifications, and menu feedback  
Status: **Verification required** — the repository does not currently contain the original product page, receipt, or full license text.

### Aigei

| Asset | Identified source | Project use | Status |
| --- | --- | --- | --- |
| `风吹树叶、微风_爱给网_aigei_com_1_` | Aigei (`aigei.com`), identified by filename | Wind and leaves ambience | Verification required: confirm author, original URL, and current license. |

### Other imported audio

The repository also contains audio groups whose original provider is not currently documented:

- `OFD_BGM_1` through `OFD_BGM_8`
- `SpedUp_Basement_01` through `SpedUp_Basement_03`
- `Ambient_TreesAndWind`
- `SFX_Background`
- `gu_zhong_gong_yuan_1`
- `070916_Machine_room_air_fan_1_wav`
- `070916_Machine_room_transformer_hum_1_wav`
- `Sewing_machine__1_` and `Sewing_machine__2_`
- `SW_radio-*`, `SW_radio_creepy-*`, and `SW_trombone-*`
- `SFX_Launcher_Drag`, `SFX_Launcher_Launch`, `SFX_Launcher_Stop`, and `SFX_Launcher_Wall`

**Verification required:** identify the creator, source URL, download date, license, and modification history for every audio file that is included in the public source repository or downloadable build.

If a track or effect cannot be cleared for redistribution, replace it before publishing.

## 6. Research and creative references

The story uses public historical and urban-transformation research as background. These references are not presented as evidence that every fictional event happened.

- Shanghai Putuo, “One Factory, One Memory: Chunming Woolen Mill”  
  <https://www.shpt.gov.cn/csjd-jiedaozhen/gyyc-csjd/20220211/832285.html>
- Shanghai Industrial Transformation and Development Research Institute, “The Birth of M50, an Art Landmark on the Suzhou Creek”  
  <https://m.thepaper.cn/newsDetail_forward_8240456>
- National Bureau of Statistics of China, “Industry Developing Rapidly amid Adjustment”  
  <https://www.stats.gov.cn/zt_18555/ztfx/yjsld/202303/t20230301_1920322.html>
- Shanghai Observer, “The Most Complete National Textile Industrial Park Preserved along the Suzhou Creek — M50”  
  <https://www.shobserver.cn/wx/detail.do?id=40255&u=>
- Shanghai Putuo, “Industrial Heritage: When a Traditional Textile Workshop Meets Contemporary Aesthetic Life”  
  <https://www.shpt.gov.cn/zhengwu/wbcg-wljwhyc/2024/106/161154.html>

The project is a fictionalized interpretation rather than a documentary, historical reconstruction, or official M50 product.

## 7. Tools and acknowledgments

With thanks to:

- GitHub and the Game Off 2026 organizers
- Epic Games and the Unreal Engine documentation community
- TheJinxedArtist for UE5 Pixel Perfect
- The creators and maintainers of all fonts, sounds, models, and tools used during production
- The Old Mill Dream team for concept development, production, testing, and review

Tool and AI assistance is described in `AI_USAGE.md`.

## 8. Included MIT license — UE5 Pixel Perfect

```text
MIT License

Copyright (c) 2026 TheJinxedArtist

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 9. Publication checklist

- [ ] Replace or clear every **Verification required** item.
- [ ] Record the exact URL and license version for each downloaded sound.
- [ ] Confirm all font redistribution rights.
- [ ] Confirm the provenance of all 41 building modules, foliage, character parts, and textures.
- [ ] Add voice performers, synthesis tools, and source material if voice-over is present.
- [ ] Confirm that Epic template and Marketplace terms permit the chosen public source distribution.
- [ ] Confirm that credits match the final packaged build.
- [ ] Keep copies of invoices, licenses, and source records outside the public repository where confidentiality is required.
