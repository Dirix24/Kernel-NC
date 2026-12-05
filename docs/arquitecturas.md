# Arquitecturas de Kernel-NC Universal

| Arquitectura | Configuración | Evidencia |
|---|---|---|
| AMD64 | Debian estándar y seguro | Compilaciones, QEMU, OVMF, recuperación y un arranque físico comunicado en ASUS X550LC. Quedan comprobaciones de dispositivos en el equipo. |
| ARM64 | Primer perfil de QEMU virt | CI de compilación y arranque definido. Sin validación física. |
| RISC-V 64 | Primer perfil de QEMU virt | CI de compilación y arranque definido. Sin validación física. |
| x86 32 | Pendiente | Sin compilación ni arranque de Kernel-NC. |
| ARM32 | Pendiente | Sin compilación ni arranque de Kernel-NC. |
| PowerPC | Pendiente | Sin compilación ni arranque de Kernel-NC. |
| LoongArch 64 | Pendiente | Sin compilación ni arranque de Kernel-NC. |

Linux 6.12 LTS es la fuente común. Para ARM64 y RISC-V usa `scripts/build-cross ARQUITECTURA DIRECTORIO_NUEVO` con el compilador cruzado y sus dependencias. Se conservan Image, módulos, configuración y manifiesto por arquitectura. La prueba inicial verifica el arranque en virt, la identidad y un sondeo básico de memoria. El tráfico de red, E/S y los paquetes instalables de estas plataformas tienen validaciones pendientes.

`scripts/architecture` identifica la arquitectura del kernel en ejecución. `scripts/architecture --check-deb PAQUETE` comprueba el ABI Debian antes de que el operador instale manualmente. El firmware y el gestor de arranque deben elegir un binario nativo de la máquina. En cada kernel, modalias, udev y la carga de firmware de Linux se ocupan de la detección de dispositivos. Una imagen multiarquitectura deberá ofrecer entradas nativas separadas y conservar las políticas de confianza de cada plataforma.

Main es la referencia común. Cada rama de arquitectura avanza desde main sin force-push. Los cambios compartidos regresan a main mediante PR y se propagan a las ramas de plataforma mediante fast-forward si no divergen, o mediante una fusión revisada si ya contienen trabajo propio. Cada rama conserva su guía en `architectures/PLATAFORMA/README.md`. Una rama reservada para una plataforma pendiente solo indica su línea de trabajo.

Antes de eliminar ramas antiguas, compara sus commits con main, revisa PR abiertos y conserva etiquetas, artefactos y evidencias. Solicita autorización expresa para cada grupo que se vaya a eliminar. Conserva RC1.
