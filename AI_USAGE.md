# AI Use Disclosure

## Summary

AI-assisted tools were used during the development of *The Old Mill Dream*. Their main documented uses were technical debugging, Unreal Engine Blueprint inspection and implementation assistance, documentation organization, and wording review.

The team remained responsible for the game's creative direction, scope, systems, asset selection, final integration, and acceptance decisions. The shipping game does not contain an in-game generative AI system, online chatbot, or model API call.

## Tools and documented use

| Tool or service | Documented use | Human oversight |
| --- | --- | --- |
| OpenAI Codex | Development documentation, Unreal Engine Blueprint inspection and implementation assistance, static diagnosis, scripting support, UI/input debugging, packaging checks, and technical writing | Team members selected tasks, reviewed proposed changes, confirmed affected assets, and performed or scheduled runtime testing |
| Unreal Engine ModelContextProtocol tooling | Editor and toolset access used in the development workflow for reading assets, inspecting Blueprint graphs, compiling, and saving approved changes | The editor state and target assets were checked by the human developer |
| Unreal Engine 5.8 | Engine, Blueprint system, rendering, audio, UMG, and packaging | Core creative and integration decisions remained with the team |
| Blender | Model inspection, material preparation, and source-asset workflow | Final model and material selection was reviewed by the team |
| Figma-based UI workflow | Source layout organization and sprite preparation | UI labels, visual hierarchy, and final states were selected by the team |

The repository history and local development records may contain additional AI-assisted documentation, diagnostics, or code suggestions. This disclosure focuses on material uses connected to the game's development and submission.

## Creative and asset workflow

### Code and Blueprint logic

AI assistance was used to:

- Inspect Blueprint graphs and property values
- Draft or propose node connections
- Diagnose input, UI, placement, camera, and other gameplay problems
- Produce check and verification scripts
- Review implementation logic against written requirements

The team reviewed changes in Unreal Engine and retained responsibility for their behavior.

### Documentation and narrative organization

AI assistance was used to:

- Summarize development records
- Organize design and submission documentation
- Check consistency between different planning documents
- Suggest wording and structure for technical documentation

The final story, characters, dialogue, and creative boundaries were reviewed and selected by the team.

### Concept and visual reference work

The project contains prompt files and generated visual references created for environment and visual-development exploration. These references helped evaluate lighting, fog, industrial architecture, and composition.

The repository does not contain a complete provenance ledger proving which generated reference images were imported directly into the final game. Before public release:

1. Check every generated image or texture used in the final package.
2. Add each one to `THIRD_PARTY_NOTICES.md` or this disclosure.
3. Identify the service or model used when required by that service's terms.
4. Confirm that the final image has been reviewed and approved by the team.

### Voice and audio

No synthesized voice files were found under the audited `Content/Art/Audio` paths. If synthesized speech or AI-generated music is added to a later build, the final disclosure must state:

- The product or service used
- Which lines or tracks were generated
- Whether the voice is intended to emulate a real person
- Which files appear in the submitted build

## In-game AI

No runtime generative AI feature is documented for the current game.

The “Signal Device” in the story is a fictional character. Its behavior is implemented through written dialogue and game logic; it is not evidence that the shipping game calls an AI model or performs live content generation.

## Suggested itch.io disclosure

The following text can be used after the final asset audit:

```text
AI-assisted development tools were used for Unreal Engine Blueprint inspection and debugging, implementation support, technical documentation, and wording review. Human team members set the creative direction, reviewed changes, and integrated the final work.

Some AI-assisted visual references were used during concept development. The final build does not contain an in-game generative-AI feature or call an AI model at runtime.
```

If the final build contains AI-generated textures, audio, models, or voice, replace the second paragraph with a precise list of those assets and services.

## Non-AI disclosure

AI assistance should not be described as replacing the team's authorship. The project combines:

- Human-authored design and implementation decisions
- Human-tested Unreal Engine integration
- Team-selected third-party and original assets
- Human review of final dialogue, visuals, and packaging

## Final verification checklist

- [ ] Confirm every AI-assisted tool used in the final build
- [ ] List any generated imagery or textures present in the build
- [ ] List any synthesized or cloned voice performance
- [ ] List any AI-generated music or sound effects
- [ ] Confirm that no runtime AI claim is made without an implemented feature
- [ ] Ensure the GitHub README, itch.io page, and jam submission answer are consistent
- [ ] Do not publish false claims that AI was or was not used
