# Validación de la base

La comprobación local de Linux 6.12.120 produjo una firma válida de Greg Kroah-Hartman con la huella primaria `647F28654894E3BD457199BE38DBBDC86092693E`. El resumen SHA-256 del archivo verificado queda fijado en `upstream/SHA256SUMS`.

La sintaxis de ambos scripts se comprobó con `bash -n`. El entorno local carece de Bison, Flex y QEMU. La compilación, el empaquetado y el arranque se comprueban en el flujo AMD64 Universal de GitHub Actions. La publicación de la versión Alpha queda condicionada al resultado de estas pruebas.

## Resultado de referencia

La [ejecución inicial en main](https://github.com/Dirix24/Kernel-NC/actions/runs/47005070082) completó el empaquetado Debian, el arranque en QEMU y la subida de artefactos. La validación ampliada registra hitos separados para módulos, almacenamiento, red y arranque.

La prueba ampliada se repitió localmente con QEMU 10.0.13 y el paquete de esa ejecución. Pasaron la verificación SHA-256, la comparación de la imagen, la carga de ambos módulos VirtIO, la escritura y lectura en ext4 y los tres pings a la puerta de enlace virtual. El invitado se apagó tras registrar los cuatro hitos.
