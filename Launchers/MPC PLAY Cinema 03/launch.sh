#!/bin/sh
# Cinema 0.3 standalone; separate from 0.1 and all MODUX launchers.
PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin
export PATH
D=${AZ0X_SCRIPT_SRCDIR:-$(dirname "$0")}
D=$(cd "$D" && pwd) || exit 1
LOG="$D/cinema03.txt"
UNIT=mpc-play-cinema03
if systemctl is-active --quiet "$UNIT.service" || systemctl is-active --quiet mpc-play-cinema02.service || systemctl is-active --quiet mpc-play-cinema-test.service; then exit 0; fi
: > "$LOG" || exit 1
exec >> "$LOG" 2>&1 || exit 1
printf 'MPC PLAY Cinema 0.3 - explorador y reproductor\n'; date
fail() { printf 'NO INICIADO: %s\n' "$*"; exit 1; }
[ "$(uname -m)" = aarch64 ] || fail 'Se requiere Linux ARM64.'
command -v systemd-run >/dev/null 2>&1 || fail 'systemd-run ausente.'
systemctl is-active --quiet acvs || fail 'El entorno musical acvs no esta activo.'
for f in bin/browser bin/ffplay run.sh; do [ -f "$D/$f" ] || fail "No se encuentra $f"; done
DRM=0; for c in /dev/dri/card*; do [ -c "$c" ] && DRM=1; done
[ "$DRM" -eq 1 ] || fail 'No hay tarjeta DRM.'
[ -d /dev/snd ] || fail 'No hay /dev/snd.'
STAGE=$(mktemp -d /tmp/mpc-play03.XXXXXX) || fail 'No se puede crear carpeta temporal.'
cleanup() { case "$STAGE" in /tmp/mpc-play03.??????) rm -f "$STAGE/ffplay" "$STAGE/browser" "$STAGE/run.sh"; rmdir "$STAGE" 2>/dev/null || :;; esac; }
trap cleanup EXIT
trap 'exit 1' HUP INT TERM
cp "$D/bin/ffplay" "$STAGE/ffplay" && cp "$D/bin/browser" "$STAGE/browser" && cp "$D/run.sh" "$STAGE/run.sh" && chmod 700 "$STAGE/browser" "$STAGE/ffplay" || fail 'No se pudieron preparar los motores.'
printf '\n-- Verificacion ARM64 --\n'
"$STAGE/browser" --version || fail 'El explorador no se ejecuta en este sistema.'
"$STAGE/ffplay" -version || fail 'El reproductor no se ejecuta en este sistema.'
CARD=
for f in /sys/class/drm/card*-DSI-*/status; do
  [ -r "$f" ] && [ "$(cat "$f")" = connected ] || continue
  n=${f#/sys/class/drm/card}; CARD=${n%%-*}; break
done
readconfig() { if [ -f "$D/$1" ]; then tr -d '\r' < "$D/$1" | head -n 1; fi; }
AUDIO=$(readconfig audio-device.txt)
ROT=$(readconfig rotation.txt)
case "$ROT" in clock|cclock|none) ;; *) ROT=cclock;; esac
TOUCH=$(readconfig touch-mode.txt)
case "$TOUCH" in auto|screen|landscape) ;; *) TOUCH=auto;; esac
printf 'DRM: %s\nALSA: %s\nRotacion: %s\nTactil: %s\n' "${CARD:-auto}" "${AUDIO:-default}" "$ROT" "$TOUCH"
# The unit manages restoration on normal exit, crash or its 8-hour safety limit.
systemd-run --wait --collect --unit="$UNIT" \
  --property=RuntimeMaxSec=8h --property=TimeoutStopSec=5s \
  '--property=ExecStopPost=/usr/bin/systemctl start acvs' \
  /bin/sh "$STAGE/run.sh" "$STAGE/browser" "$STAGE/ffplay" "$D" "$LOG" "$CARD" "$AUDIO" "$ROT" "$TOUCH"
RC=$?
printf '\nServicio Cinema terminado: %s\n' "$RC"
systemctl is-active acvs || :
exit "$RC"
