#!/bin/sh
PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin
export PATH
BROWSER=$1; PLAYER=$2; D=$3; LOG=$4; CARD=$5; PCM=$6; ROT=$7; TOUCH=$8
if [ -f "$LOG" ]; then exec >> "$LOG" 2>&1; fi
[ -x "$BROWSER" ] && [ -x "$PLAYER" ] && [ -d "$D" ] || exit 2
USB=$(cd "$D/../.." && pwd) || exit 2
systemctl is-active --quiet acvs || exit 3
sync
printf '\n-- Liberacion temporal de pantalla y audio --\n'
systemctl stop acvs || exit 4
export SDL_VIDEODRIVER=kmsdrm SDL_AUDIODRIVER=alsa SDL_AUDIO_ALSA_DEBUG=1
MPC_PLAY_ROTATE=$ROT; MPC_PLAY_TOUCH_CONFIG=$TOUCH
MPC_PLAY_SAMPLE_CONFIG="$D/sample-folder.txt"
export MPC_PLAY_ROTATE MPC_PLAY_TOUCH_CONFIG MPC_PLAY_SAMPLE_CONFIG
if [ -n "$CARD" ]; then SDL_KMSDRM_DEVICE_INDEX=$CARD; export SDL_KMSDRM_DEVICE_INDEX; fi
if [ -n "$PCM" ]; then AUDIODEV=$PCM; export AUDIODEV; fi
"$BROWSER" "$PLAYER" "$USB" "$D/Videos"
RC=$?
printf '\nExplorador terminado: %s. Systemd vuelve a iniciar acvs.\n' "$RC"
exit "$RC"
