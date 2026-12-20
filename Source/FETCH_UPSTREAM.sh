#!/bin/sh
# Fetch the complete, exact upstream source archives from official distribution hosts.
set -eu
cd "$(dirname "$0")"
curl -fL --retry 2 -o ffmpeg-7.1.3.tar.xz https://ffmpeg.org/releases/ffmpeg-7.1.3.tar.xz
curl -fL --retry 2 -o SDL2-2.32.10.tar.gz https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz
sha256sum -c SHA256SUMS.txt
