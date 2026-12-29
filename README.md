# SRB2 en Español (v2.2.15)

Traducción al español de **Sonic Robo Blast 2** compilada directamente en el código C del motor, con soporte para tildes, ñ, ¿ y ¡. 100% compatible con servidores online vanilla sin desincronizaciones.

## Descargas

Todas las versiones están en [**Releases de `SRB2-Spanish`**](https://github.com/trulydza/SRB2-Spanish/releases/latest):

| Plataforma | Archivo | Cómo usar |
| :--- | :--- | :--- |
| **Windows** (64-bit) | `SRB2_Spanish_Windows_v2.2.15.zip` | Descomprimir, copiar los 4 `.pk3` base y abrir `SRB2 Spanish.exe` (autocarga `addons/srb2_spanish_gfx.pk3`, sin `.bat`). |
| **Linux** (64-bit) | `SRB2_Spanish_Recomp_Linux_v2.2.15.tar.gz` | Extraer y ejecutar `./Jugar_online.sh` (detecta assets locales, del sistema o Flatpak). |
| **Android** (arm64) | `SRB2_Spanish_Recomp_v1.3.1_Android.apk` | Instalar APK y copiar los 4 `.pk3` base en `/sdcard/SRB2/`. |

## Archivos base requeridos

Por derechos de autor no se incluyen los 4 archivos oficiales de SRB2 v2.2.15:

`srb2.pk3` · `zones.pk3` · `characters.pk3` · `music.pk3`

Cópialos desde tu instalación de PC o extráelos gratis desde [srb2.org/download](https://www.srb2.org/download/) junto al ejecutable (o en `/sdcard/SRB2/` en Android).

## Extras

- **Mystic Realm CE (MRCE) en Español:** [Descargar en Releases](https://github.com/trulydza/SRB2-Spanish/releases/tag/mrce-es).

## Código fuente y compilación

- **Windows / Linux:** rama `main`
- **Android:** rama `android-port`
- Arquitectura, reglas de traducción y pasos de compilación en [`GUIA.md`](./GUIA.md).

## Créditos y licencia

- Traducción, recompilación y ports: Daza ([@trulydza](https://github.com/trulydza))
- Juego base: Sonic Team Junior ([STJr/SRB2](https://github.com/STJr/SRB2))
- Port Android de referencia: [thegreatbbd94-ux](https://github.com/thegreatbbd94-ux/SRB2-Android-Port) · OpenGL ES: gl4es (ptitSeb)

Licencia **GPL-2.0**, igual que Sonic Robo Blast 2.
