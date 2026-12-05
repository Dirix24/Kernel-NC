# Kernel-NC arm32

ARM de 32 bits. La cobertura de SoC, firmware y DTB por placa sigue pendiente.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

El perfil inicial usa multi_v7_defconfig y ARMv7 hard-float en QEMU virt con Cortex-A15. Usa `scripts/build-cross arm32 DIRECTORIO_NUEVO` con `arm-linux-gnueabihf-gcc`. El archivo Image de salida contiene un zImage. Las placas necesitan su DTB, cadena de arranque y firmware.

## Verificación

Se aprobaron dos vCPU, memoria, ext4, eco TCP VirtIO y `qrtr`. QEMU expone los recursos PCI bajo 4 GiB.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).
