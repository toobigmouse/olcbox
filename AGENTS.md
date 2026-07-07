# AGENTS.md - Olcbox Repository

## What This Is

Kotlin Multiplatform (KMP) + Compose Desktop/Mobile app. Three Gradle modules:
- `sharedUI` — KMP library (UI, data, VPN logic)
- `androidApp` — Android shell
- `desktopApp` — Desktop JVM shell (Compose Desktop)

Package root: `org.olcbox.app`

## Prerequisites

- JDK 17+ (CI uses 21)
- **olcrtc** repo cloned as a sibling directory (`../olcrtc`)
  - Override with: `OLCRTC_REPO=/path/to/olcrtc`
  - Relative paths resolve from project root
- Android: Android SDK, NDK `28.2.13676358`, gomobile, mage
- Desktop native assets: Go toolchain

## Verification Commands

```bash
# Main CI check (what PRs run):
./gradlew :sharedUI:jvmTest :desktopApp:compileKotlin :androidApp:assembleDebug

# Just JVM tests:
./gradlew :sharedUI:jvmTest

# Android debug build:
./gradlew :androidApp:assembleDebug

# Run desktop app:
./gradlew :desktopApp:run
```

## Important Quirks

- **Desktop app needs native assets built first.** `run`, `packageRelease*`, etc. depend on `verifyDesktopNativeResources`. The Go binaries (`olcrtc`, `hev-socks5-tunnel`) and data files are fetched/built automatically on first run.
- **`OLCRTC_REPO` is critical.** Desktop builds compile Go binaries from that repo. Without it and the sibling `olcrtc` clone, desktop builds fail at native resource verification.
- **Android release builds require `keystore.properties`** at repo root. Debug builds work without it.
- **No lint/format tools configured.** No ktlint, detekt, or editorconfig. Code style is informal — follow existing patterns.
- **Tests are JVM-only.** `commonTest` and `jvmTest` directories under `sharedUI/src/`. Run with `:sharedUI:jvmTest`.
- **`sharedUI:olcrtc-bin`** is a Gradle subproject for Android olcrtc AAR packaging. Don't modify without understanding the AAR/gomobile flow.

## Build Outputs

| Target | Output path |
|---|---|
| Android debug APK | `androidApp/build/outputs/apk/debug/` |
| macOS DMG | `desktopApp/build/compose/binaries/main-release/dmg/` |
| Windows EXE/MSI | `desktopApp/build/compose/binaries/main-release/exe/` or `msi/` |
| Linux AppImage | `desktopApp/build/compose/binaries/main-release/appimage/` |

## Environment Variables

| Variable | Purpose |
|---|---|
| `OLCRTC_REPO` | Path to olcrtc Go repo (default: `../olcrtc`) |
| `OLCBOX_LINUX_PRIVILEGE` | Override Linux privilege method (`sudo` or `pkexec`) |
| `APPIMAGETOOL` | Path to appimagetool for Linux packaging |

## Source Layout

- `sharedUI/src/commonMain/` — All shared Kotlin/Compose code
- `sharedUI/src/commonTest/` — Shared tests
- `sharedUI/src/jvmTest/` — JVM-specific tests
- `desktopApp/src/main/kotlin/main.kt` — Desktop entrypoint
- `androidApp/src/main/` — Android entrypoint + JNI configs
- `iosApp/` — Xcode project for iOS shell
