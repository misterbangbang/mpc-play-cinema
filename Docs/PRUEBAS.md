# Validación Cinema 0.3
- 0.2 confirmada por el usuario en la Live III firmware 3.11: explorador,
  imagen, sonido, barra temporal, play, pausa y stop.
- Explorador ARM64 bajo QEMU/SDL dummy: selección de archivo con espacios,
  ejecución de reproductor simulado y regreso al explorador; creación
  explícita de Samples, confirmación de ruta, persistencia y recarga.
- Grabador ARM64 bajo QEMU: prueba de datos PCM con 48 kHz estéreo (38400
  frames, 153600 bytes) y 44,1 kHz mono (9600 frames, 19200 bytes).
  Ambos WAV se abrieron y leyeron con el parser wave.
- Integración FFplay ARM64 con vídeo H.264/AAC sintético de 5 s:
  se invocó la misma función REC/STOP del menú, automáticamente en una
  compilación de pruebas, sin interacción humana. Grabó 53248 frames
  estéreo PCM 16 bits a 44100 Hz (1,207 s, 212992 bytes). Muestra pico 2979;
  audio no nulo. La reproducción continuó hasta 4,96 s y finalizó RC=0;
  salida de reproducción 892928 bytes PCM. El disparador automático
  de prueba se eliminó de la compilación final.
- Binarios de salida ARM64, manifest y scripts revisados; parche aplicable
  a FFmpeg original. Los fuentes completos y receta se incluyen.
- Pendiente: prueba física REC/STOP táctil, destino real SSD, latencia,
  importación del WAV por MPC y grabación prolongada. La prueba emulada
  no implica que la 0.3 ya esté validada en la Live III.

## Resultado posterior en hardware real
El autor confirmó que Cinema 0.3 guarda la captura WAV en la tarjeta SD correctamente en la Akai MPC Live III (firmware 3.11). La reproducción, los controles y la captura se consideran validados en esa unidad; SSD, importación al sampler, otros vídeos y firmware todavía requieren comprobación más amplia.
