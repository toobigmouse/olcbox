package org.olcbox.app.vpn

import kotlinx.serialization.Serializable
import kotlinx.serialization.json.Json
import org.olcbox.app.desktop.DesktopPaths
import java.nio.file.Files
import java.nio.file.Path

@Serializable
data class DesktopFilterSettings(
    val enabled: Boolean = false,
    val blockedDomains: Set<String> = emptySet(),
    val blockedCidrs: Set<String> = emptySet()
)

class JvmDesktopFilterSettingsStore(
    private val file: Path = DesktopPaths.appDataDir().resolve("desktop_filter_settings.json")
) {
    suspend fun load(): DesktopFilterSettings {
        return runCatching {
            if (!Files.exists(file)) return DesktopFilterSettings()
            json.decodeFromString(DesktopFilterSettings.serializer(), Files.readString(file))
        }.getOrDefault(DesktopFilterSettings())
    }

    suspend fun save(settings: DesktopFilterSettings) {
        Files.createDirectories(file.parent)
        Files.writeString(
            file,
            json.encodeToString(DesktopFilterSettings.serializer(), settings)
        )
    }

    private companion object {
        val json = Json {
            ignoreUnknownKeys = true
            encodeDefaults = true
            prettyPrint = true
        }
    }
}
