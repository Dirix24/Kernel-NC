# Arquitecturas de Kernel-NC Universal

| Arquitectura | Configuración | Evidencia |
|---|---|---|
| AMD64 | Debian estándar y seguro | Compilaciones, QEMU, OVMF, recuperación y un arranque físico comunicado en ASUS X550LC. Quedan comprobaciones de dispositivos en el equipo. |
| ARM64 | Perfil QEMU virt | Image y módulos compilados, SHA-256 verificado, arranque e identidad aarch64 aprobados. Hardware físico pendiente. |
| RISC-V 64 | Perfil QEMU virt | Image y módulos compilados, SHA-256 verificado, arranque con OpenSBI e identidad riscv64 aprobados. Hardware físico pendiente. |
| x86 32 | Experimental | Compilación cruzada y arranque básico en QEMU. |
| ARM32 | Experimental | Compilación cruzada y arranque básico en QEMU. |
| POWER ppc64le | Experimental | Arranque pSeries y comprobaciones de memoria, ext4, TCP y módulos en QEMU. |
| LoongArch64 | Experimental | Arranque EFI y comprobaciones de memoria, ext4, TCP y módulos en QEMU. |

La [ejecución cruzada](https://github.com/Dirix24/Kernel-NC/actions/runs/47509141367) usó el commit `fd81d24c4319583fe53b9adffed3194e628f6029`.

| Artefacto experimental | SHA-256 del ZIP de CI |
|---|---|
| [ARM64](https://github.com/Dirix24/Kernel-NC/actions/runs/47509141367/artifacts/15929037887) | `2e2d9fe2ba923a96f0c76a9fc1ab6a0cc255296545184a2bb89555e5691dcb35` |
| [RISC-V](https://github.com/Dirix24/Kernel-NC/actions/runs/47509141367/artifacts/15928980504) | `5a16f06fea5e50d46b7dbef11e8cb1a3fb8743b3897ee1a09e58ca57e373d0b0` |

Linux 6.12 LTS es la fuente común. Para ARM64 y RISC-V usa `scripts/build-cross ARQUITECTURA DIRECTORIO_NUEVO` con el compilador cruzado y sus dependencias. Se conservan Image, módulos, configuración y manifiesto por arquitectura. La prueba inicial verifica el arranque en virt, la identidad y un sondeo básico de memoria. El tráfico de red, E/S y los paquetes instalables de estas plataformas tienen validaciones pendientes.

`scripts/architecture` identifica la arquitectura del kernel en ejecución. `scripts/architecture --check-deb PAQUETE` comprueba el ABI Debian antes de que el operador instale manualmente. `scripts/architecture --select-deb DIRECTORIO` selecciona un único paquete compatible verificado por SHA-256. El firmware y el gestor de arranque deben elegir un binario nativo de la máquina. En cada kernel, modalias, udev y la carga de firmware de Linux se ocupan de la detección de dispositivos. Una imagen multiarquitectura deberá ofrecer entradas nativas separadas y conservar las políticas de confianza de cada plataforma.

Main es la referencia común. Cada rama de arquitectura avanza desde main sin force-push. Los cambios compartidos regresan a main mediante PR y se propagan a las ramas de plataforma mediante fast-forward si no divergen, o mediante una fusión revisada si ya contienen trabajo propio. Cada rama conserva su guía en `architectures/PLATAFORMA/README.md`. Una rama reservada para una plataforma pendiente solo indica su línea de trabajo.

Antes de eliminar ramas antiguas, compara sus commits con main, revisa PR abiertos y conserva etiquetas, artefactos y evidencias. Solicita autorización expresa para cada grupo que se vaya a eliminar. Conserva RC1.

Las futuras plataformas MIPS/MIPS64 requieren definir endian, ABI, placa QEMU y firmware por perfil. S390x requiere su imagen y consola nativas y un invitado QEMU de la misma arquitectura. Cada plataforma debe tener pruebas y manifiestos independientes antes de distribuirse. Véase el [contrato para distribuciones](integracion-distribuciones.md).

Consulta [las evidencias por arquitectura](evidencias-universal.md) para ver las pruebas funcionales y los manifiestos.
