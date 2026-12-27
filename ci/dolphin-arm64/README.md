# Native ARM64 Dolphin touch candidate (source preparation only)

Goal: respect the regular double-click setting for native touch gestures: first tap selects a file, a second timely tap on the same file opens it. Preserve stock single-click setting when deliberately enabled, native scrolling, pinch, selection mode, physical mouse, and unrelated applications. This is a Dolphin-only patch, not global pointer emulation.

## Exact source and verification

- KDE Dolphin 26.12.0, official release-service tar: `https://download.kde.org/stable/release-service/26.12.0/src/dolphin-26.12.0.tar.xz` SHA-256 `9183717f72c2a937fead2a5819b5d6f400c38b1345e73fa389a456d20d586a16` (exact official Arch package recipe 26.12.0-1). The actual detached signature was verified using the official recipe-listed Heiko Becker public fingerprint `D81C0CB38EB725EF6691C385BB463350D6EF31EF`; source copyright/license retained (LGPL-2.0-or-later).
- `dolphin-touch-doubletap.patch` SHA-256 `a3d8ec5e1910f8c09a2579d2a15113361a2630e62ae893de9cd405a3fe17eaf8` applied and reverse-checked against complete verified source. Isolated C++17 double-tap state compiled with `-Wall -Wextra -Werror`; 12 assertions passed. Actual Qt event/runtime integration not yet validated.
- Custom package recipe `26.12.0-1.1` aarch64 uses standard signature and checksum verification; compiles exact touched controller object first, then full makepkg. No Android/phone operations. Local native full build unavailable (no CMake/Ninja/moc host and no complete native dependency environment); native GitHub workflow prepared.
- Dependency pin combines the actual historical signed 594-package KDE runtime lock with only the 39 previously verified ARM build-only packages from successful native KWin workflow, retaining historical versions for every overlap. Exactly 633 signed package archives, 734,532,788 bytes compressed. Any mirror mismatch, missing package, package signature failure, conflicting dependency or version mismatch must stop rather than bypass package validation. No source download or build from arbitrary dependency URLs. Native transaction not yet attempted for this candidate.

## Workflow and status

A single standard public GitHub-hosted `ubuntu-24.04-arm` job, manual `workflow_dispatch` only, read-only contents token, pinned GitHub actions, 120-minute timeout. Public repository guard avoids running on private compute. Standard runner compute is free for public repositories per GitHub: https://docs.github.com/en/actions/reference/runners/github-hosted-runners . The `upload_artifact` option defaults false; opt in only after checking free artifact storage. Output cap 100 MB, artifact retention 1 day, no cache or release publishing. The workflow checks native package metadata, AArch64 ELF, exact digest and receipt; outputs an unsigned project candidate only, not a trusted package for installation. Standard local signing and independent rollback/testing are separate steps. No full package build, phone installation or hardware test claimed.

## Current draft gate

The pinned mirror HEAD audit reached 607/633 exact lengths; 18 historical package URLs returned HTTP404 and eight transient network errors. Do not dispatch this lock until every required archive is available with exact SHA and signature. 
ative-dolphin-arm64.yml is preserved here as an inactive recipe, not installed into .github/workflows yet. The local authorized package cache may enable a later offline build; no third-party package binaries are published here.
