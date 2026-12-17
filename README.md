# Cyber Engine Tweaks Window Manager

**Cyber Engine Tweaks Window Manager (CETWM / WM)** is a tool for managing CET windows, it supports:

- Hiding Windows
- Locking Windows In Place
- Automatic Detection

> **Note:** Due to CET limitations it may detect windows that no longer exist, those can easily be omitted from the list.

### Mirrors

This mod is also available on [NexusMods](https://www.nexusmods.com/cyberpunk2077/mods/18448?tab=description)

## Releasing

Releases are handled by the `Release` workflow (`.github/workflows/publish.yml`).

To release, run **Actions → Release → Run workflow** and provide:

- `version`: strict semver in `X.Y.Z` form, e.g. `2.1.3`.
- `changelog`: Markdown release notes.

The workflow bumps `Main.cpp` and the CET `init.lua`, prepends `CHANGELOG.md`, commits and tags the changes, builds the RED4ext plugin, packages the mod archive, creates a GitHub release, and uploads the archive to NexusMods.
