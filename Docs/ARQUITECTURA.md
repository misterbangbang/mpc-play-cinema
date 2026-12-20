# MPC PLAY Cinema 0.3
Mantiene el motor y funciones de Cinema 0.2: FFplay 7.1.3 + SDL 2.32.10,
Linux AArch64, KMS/DRM y ALSA, decodificacion por software. Las dos versiones
son lanzadores aislados. No instala ni cambia software permanente de Akai.

Novedad de 0.3: el callback SDL toma los bloques PCM S16 de audio decodificado
antes del mezclado de volumen y los copia a un anillo SPSC de 4 MiB. Una hebra
SDL independiente consume y escribe un WAV PCM little-endian. El callback
no hace I/O de disco ni espera a la hebra. Al pulsar STOP se cierra la entrada
del anillo, se drena, se corrige la cabecera RIFF, se fsync y se cierra el
archivo. La interfaz sondea el resultado y muestra aviso temporal.
Si el disco no mantiene el ritmo, se finaliza avisando de captura parcial.
La grabacion se finaliza tambien en salidas normales. RIFF clasico limitado
a menos de 4 GiB; no se promete recuperacion tras corte abrupto de corriente.
Frecuencia y numero de canales corresponden al audio de salida de FFplay.
No se captura el microfono, no se alteran proyectos de usuario.
Destino: seleccion explicita en el explorador y configuracion en su propia
carpeta de launcher. Se verifica la ruta al iniciar reproduccion.
El usuario puede crear Samples solo si pulsa Crear Samples expresamente.
No se monta ni formatea ningun dispositivo.
