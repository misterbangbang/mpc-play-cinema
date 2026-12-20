# MPC PLAY Cinema
**Open-source cinema and sound sampling for Akai MPC Live III standalone.**

[Español](#español) · [English](#english) · [Release v0.3](https://github.com/misterbangbang/mpc-play-cinema/releases/tag/v0.3)

## Español

MPC PLAY Cinema convierte la MPC Live III en un reproductor multimedia independiente y permite capturar fragmentos del audio de tus vídeos para usarlos como samples. No requiere ordenador durante la reproducción.

### Funciones de la versión 0.3

- Explorador táctil de películas en USB, SD y almacenamiento montado.
- Reproducción de vídeo y audio a pantalla completa con FFplay.
- Barra de tiempo, pausa, avance y retroceso; controles autoocultables.
- Captura digital de audio mediante REC/STOP, sin detener la película.
- WAV PCM de 16 bits en una carpeta elegida por el usuario; nombres únicos y aviso de guardado.
- Regreso al entorno MPC.

**Hardware probado:** una Akai MPC Live III standalone con firmware 3.11. El autor confirmó reproducción, navegación, controles y grabación WAV en SD. Los demás medios, códecs, firmware y modelos requieren sus propias pruebas. No se garantiza aceleración por hardware, 4K, ni compatibilidad universal.

### Instalación (Windows / macOS / Linux)

1. Descarga el archivo **MPC_PLAY_Cinema_0.3_LiveIII.zip** desde [Releases](https://github.com/misterbangbang/mpc-play-cinema/releases).
2. Abre o extrae el ZIP en el ordenador. Copia solo la carpeta `Launchers/MPC PLAY Cinema 03` dentro de la carpeta `Launchers` del USB o SD, conservando otros lanzadores.
3. Expulsa la unidad con seguridad y conéctala a la MPC. En **Menu > Preferences > Enhancements**, activa **Enable Enhancements** y **Launchers** si todavía no lo están.
4. Guarda tu proyecto musical y baja el volumen. Abre el menú **Mode** (botón MENU de la MPC) y pasa las páginas del menú con las flechas de navegación de la pantalla hasta llegar a la **última página**. Allí encontrarás el icono **Cinema 0.3 (guardar)** junto a los demás launchers. Púlsalo para iniciar el reproductor.
5. Pulsa **Destino WAV**, elige una carpeta Samples de tu SD/SSD/USB (puedes crearla por elección expresa) y confirma **Guardar aqui**.
6. Selecciona una película o **Prueba incluida**. Toca la pantalla para mostrar los controles. Pulsa REC, y luego STOP para guardar el audio sin parar el vídeo.
7. Regresa al explorador y a MPC. Carga el WAV desde el Browser de MPC.

### Basado en lo que Akai proporciona

MPC PLAY Cinema utiliza **Launchers**, la función experimental publicada por Akai Professional en el firmware **MPC 3.11** para ejecutar aplicaciones, scripts y utilidades propias desde el menú Mode. **No se ha modificado el firmware original, no se ha sustituido ningún archivo de Akai y no se requiere un firmware personalizado.** El software reside en almacenamiento externo y utiliza las interfaces gráficas y de audio del sistema.

Cinema no instala el sistema de launchers ni modifica permanentemente el firmware. Detiene y vuelve a iniciar temporalmente el servicio musical para usar la pantalla y el audio. **Guarda antes de entrar.** No desconectes el medio durante la escritura ni apagues por la fuerza la máquina. Si falla, revisa `cinema03.txt` en la carpeta del lanzador. Uso a tu propio riesgo.

Lee [LEEME_PRIMERO.txt](LEEME_PRIMERO.txt) y [PRUEBAS](Docs/PRUEBAS.md) para más información.

## English

MPC PLAY Cinema is an independent standalone media player and movie-audio sampling tool for the Akai MPC Live III. Version 0.3 was physically tested by its author on firmware 3.11: video/audio playback, browsing and touchscreen transport, and recording a WAV to SD. Other media, codecs, firmware releases and devices have not been comprehensively validated.

### Install

1. Download **MPC_PLAY_Cinema_0.3_LiveIII.zip** from [Releases](https://github.com/misterbangbang/mpc-play-cinema/releases).
2. Open/extract the ZIP on your computer. Copy only `Launchers/MPC PLAY Cinema 03` into `Launchers` on your USB or SD. Keep your other launchers untouched.
3. Safely eject and connect to the MPC. In **Menu > Preferences > Enhancements**, switch on **Enable Enhancements** and **Launchers** if not already enabled. This project uses the existing feature; it does not install it.
4. Save your music project and reduce playback volume. Open the **Mode menu** (MPC MENU button) and use the on-screen navigation arrows to move through its pages to the **last page**. Look for **Cinema 0.3 (guardar)** alongside the other custom launchers and tap it.
5. Select **Destino WAV** (WAV destination), browse your storage, and confirm **Guardar aqui** (save here) in your Samples folder.
6. Choose a video. Touch the screen for playback controls; press **REC**, then **STOP** to capture the decoded sound to WAV without stopping the video. The notification disappears automatically.
7. Use **Peliculas** to return to the file browser and **Volver a MPC** to return to the MPC music environment. Load the sample through the MPC Browser.

### Built on Akai's provided functionality

The project uses the experimental **Launchers** feature introduced by Akai Professional in MPC 3.11, which allows user applications, scripts and utilities in the Mode menu. **The original firmware is not modified, no Akai system files are replaced, and no custom firmware is required.** The app resides on external storage and uses existing display/audio interfaces.

Official references: [MPC release notes](https://www.akaipro.com/mpc-release-notes/) · [Experimental Enhancements FAQ](https://support.akaipro.com/en/support/solutions/articles/69000885284-mpc-experimental-enhancements-frequently-asked-questions).

The launcher temporarily releases the display/audio by stopping the existing music service, then restarts it. **Save your work first.** Do not remove storage while recording or forcibly power off. No proprietary Akai firmware, music projects, VSTs, movies or commercial samples are distributed. Use at your own risk; this is an independent experimental community project, not affiliated with Akai Professional or inMusic.

## Source and build / Código fuente y compilación

- `Source/MPCLibrary/`: original browser, FFplay patch, tactile interface, font bitmap (gzip-compressed in the repository, automatically unpacked by BUILD.sh) and background WAV writer.
- `Source/BUILD.sh`: ARM64 cross-build recipe.
- `Source/FETCH_UPSTREAM.sh`: retrieves original FFmpeg 7.1.3 and SDL 2.32.10 source archives and verifies checksums.
- The release ZIP includes the complete upstream source archives, custom source, build recipe, licenses, executables and a generated test clip.
- See `Source/LEEME.txt` and `Source/toolchain-packages.txt` for the cross-toolchain requirements. Rebuild with `TOOLCHAIN=/path/to/toolchain sh Source/BUILD.sh` after obtaining upstream archives. The rebuilt executables are written under `Source/`.
- Third-party sources retain their respective licenses; the project-specific code is LGPL-2.1-or-later. See [LICENSE](LICENSE) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Community

Bug reports and contributions are welcome. Include your MPC model, firmware, storage type and container/codec. Before posting logs, remove personal paths and information. Use test media you own or have permission to use; respect copyright when distributing sampled audio.

**Project / Proyecto:** misterbangbang · MPC PLAY Cinema.
