#!/bin/sh
# Rebuild from the complete upstream archives and the Cinema 0.3 patch.
# Linux build host with Debian GCC 12 aarch64 cross toolchain, make, pkg-config, tar.
# Usage: TOOLCHAIN=/path/to/extracted/debian/toolchain sh BUILD.sh
set -eu
T=${TOOLCHAIN:?Set TOOLCHAIN to the root containing usr/bin/aarch64-linux-gnu-gcc and target dev packages.}
T=$(cd "$T" && pwd)
ROOT=$(cd "$(dirname "$0")" && pwd)
B=$(mktemp -d "${TMPDIR:-/tmp}/mpc-play-build.XXXXXX")
JOBS=${JOBS:-4}
P="$B/sdl-install"
export PATH="$T/usr/bin:$PATH"
export LD_LIBRARY_PATH="$T/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
cd "$ROOT"; sha256sum -c SHA256SUMS.txt
cd "$B"; tar xJf "$ROOT/ffmpeg-7.1.3.tar.xz"; tar xzf "$ROOT/SDL2-2.32.10.tar.gz"
cd "$B/SDL2-2.32.10"
export PKG_CONFIG_LIBDIR="$T/usr/lib/aarch64-linux-gnu/pkgconfig" PKG_CONFIG_SYSROOT_DIR="$T"
export CC="aarch64-linux-gnu-gcc --sysroot=$T" CFLAGS='-O2' CPPFLAGS="-I$T/usr/include -I$T/usr/include/libdrm" LDFLAGS="-L$T/usr/lib/aarch64-linux-gnu -Wl,-rpath-link,$T/usr/lib/aarch64-linux-gnu"
./configure --host=aarch64-linux-gnu --prefix="$P" --disable-shared --enable-static --disable-video-x11 --disable-video-wayland --disable-video-opengl --enable-video-opengles --enable-video-kmsdrm --enable-kmsdrm-shared --enable-alsa --enable-alsa-shared --disable-alsatest --disable-pulseaudio --disable-jack --disable-pipewire --disable-sndio --disable-oss --disable-video-vulkan --disable-video-directfb --disable-video-rpi --disable-video-vivante --disable-hidapi --disable-libudev
make -j"$JOBS"; make install
unset CC CFLAGS CPPFLAGS LDFLAGS PKG_CONFIG_SYSROOT_DIR
export PKG_CONFIG_LIBDIR="$P/lib/pkgconfig" PKG_CONFIG_PATH="$P/lib/pkgconfig"
cd "$B/ffmpeg-7.1.3"
if [ -f "$ROOT/MPCLibrary/bitmap_font.h" ]; then
    cp "$ROOT/MPCLibrary/bitmap_font.h" "$B/bitmap_font.h"
else
    gzip -dc "$ROOT/MPCLibrary/bitmap_font.h.gz" > "$B/bitmap_font.h"
fi
cp "$ROOT/MPCLibrary/mpc_ui.h" "$B/bitmap_font.h" "$ROOT/MPCLibrary/mpc_rec.h" fftools/
patch -p1 < "$ROOT/MPCLibrary/ffplay-touch.patch"
./configure --arch=aarch64 --target-os=linux --cross-prefix=aarch64-linux-gnu- --enable-cross-compile --sysroot="$T" --pkg-config=pkg-config --pkg-config-flags=--static --extra-cflags="-I$P/include/SDL2" --extra-ldflags="-L$P/lib" --disable-autodetect --enable-sdl2 --disable-doc --disable-debug --disable-network --disable-ffmpeg --disable-ffprobe --enable-ffplay --disable-encoders --disable-muxers --disable-devices --disable-hwaccels --disable-protocols --enable-protocol=file,pipe --disable-filters --enable-filter=abuffer,abuffersink,buffer,buffersink,aresample,aformat,format,scale,crop,transpose,hflip,vflip,rotate,setsar,setpts,anull,null --disable-postproc
make -j"$JOBS" ffplay
cp ffplay "$ROOT/ffplay-rebuilt"
aarch64-linux-gnu-gcc --sysroot="$T" -O2 -I"$P/include/SDL2" -I"$B" "$ROOT/MPCLibrary/browser.c" -L"$P/lib" -lSDL2 -lm -lpthread -o "$ROOT/browser-rebuilt"
printf 'Rebuilt ARM64 motor: %s\nBuild files: %s\n' "$ROOT/ffplay-rebuilt" "$B"
