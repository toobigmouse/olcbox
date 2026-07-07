# AGENTS.md - Репозиторий Olcbox

## Что это

Kotlin Multiplatform (KMP) + Compose Desktop/Mobile приложение. Три Gradle модуля:
- `sharedUI` — KMP библиотека (UI, данные, VPN логика)
- `androidApp` — Android оболочка
- `desktopApp` — Desktop JVM оболочка (Compose Desktop)

Корневой пакет: `org.olcbox.app`

## Предварительные требования

- JDK 17+ (CI использует 21)
- **olcrtc** репозиторий клонирован в соседнюю директорию (`../olcrtc`)
  - Переопределение: `OLCRTC_REPO=/path/to/olcrtc`
  - Относительные пути разрешаются от корня проекта
- Android: Android SDK, NDK `28.2.13676358`, gomobile, mage
- Desktop native assets: Go toolchain

## Команды проверки

```bash
# Основная CI проверка (запускается в PR):
./gradlew :sharedUI:jvmTest :desktopApp:compileKotlin :androidApp:assembleDebug

# Только JVM тесты:
./gradlew :sharedUI:jvmTest

# Android debug сборка:
./gradlew :androidApp:assembleDebug

# Запуск desktop приложения:
./gradlew :desktopApp:run
```

## Важные особенности

- **Desktop приложению нужно сначала собрать native assets.** `run`, `packageRelease*` и т.д. зависят от `verifyDesktopNativeResources`. Go бинарники (`olcrtc`, `hev-socks5-tunnel`) и файлы данных скачиваются/собираются автоматически при первом запуске.
- **`OLCRTC_REPO` критически важен.** Desktop сборки компилируют Go бинарники из этого репозитория. Без него и соседнего клона `olcrtc` desktop сборки падают на проверке native ресурсов.
- **Android release сборки требуют `keystore.properties`** в корне репозитория. Debug сборки работают без него.
- **Нет настроенных инструментов линтинга/форматирования.** Нет ktlint, detekt или editorconfig. Стиль кода неформальный — следуйте существующим паттернам.
- **Тесты только JVM.** Директории `commonTest` и `jvmTest` под `sharedUI/src/`. Запуск: `:sharedUI:jvmTest`.
- **`sharedUI:olcrtc-bin`** — Gradle подпроект для Android AAR упаковки olcrtc. Не модифицируйте без понимания AAR/gomobile процесса.

## Результаты сборки

| Цель | Путь вывода |
|---|---|
| Android debug APK | `androidApp/build/outputs/apk/debug/` |
| macOS DMG | `desktopApp/build/compose/binaries/main-release/dmg/` |
| Windows EXE/MSI | `desktopApp/build/compose/binaries/main-release/exe/` или `msi/` |
| Linux AppImage | `desktopApp/build/compose/binaries/main-release/appimage/` |

## Переменные окружения

| Переменная | Назначение |
|---|---|
| `OLCRTC_REPO` | Путь к olcrtc Go репозиторию (по умолчанию: `../olcrtc`) |
| `OLCBOX_LINUX_PRIVILEGE` | Переопределение метода повышения привилегий Linux (`sudo` или `pkexec`) |
| `APPIMAGETOOL` | Путь к appimagetool для Linux упаковки |

## Структура исходников

- `sharedUI/src/commonMain/` — Весь общий Kotlin/Compose код
- `sharedUI/src/commonTest/` — Общие тесты
- `sharedUI/src/jvmTest/` — JVM-специфичные тесты
- `desktopApp/src/main/kotlin/main.kt` — Точка входа Desktop
- `androidApp/src/main/` — Точка входа Android + JNI конфиги
- `iosApp/` — Xcode проект для iOS оболочки
