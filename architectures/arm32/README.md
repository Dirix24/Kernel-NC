# Kernel-NC arm32

ARM de 32 bits. La cobertura de SoC, firmware y DTB por placa sigue pendiente.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

El perfil inicial usa multi_v7_defconfig y ARMv7 hard-float en QEMU virt con Cortex-A15. Usa `scripts/build-cross arm32 DIRECTORIO_NUEVO` con `arm-linux-gnueabihf-gcc`. El archivo Image de salida contiene un zImage. Las placas necesitan su DTB, cadena de arranque y firmware.

## Verificación

Se aprobaron dos vCPU, memoria, ext4, eco TCP VirtIO y `qrtr`. QEMU expone los recursos PCI bajo 4 GiB.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).

## English

Uses Cortex-A15 and arm-linux-gnueabihf. Image is a zImage. PCI tests use resources below 4 GiB.

From the repository root, build with `scripts/build-cross arm32 NEW_DIRECTORY` after installing the dependencies in the [build guide](../../docs/guia.md). Verify the SHA-256 manifest before use. The cross profile passed two-vCPU, memory, ext4, VirtIO TCP and module checks in QEMU. Use the architecture-specific image and modules with the matching firmware and bootloader. Physical and secure distribution validation remain pending.

[Platform branch](https://github.com/Dirix24/Kernel-NC/tree/arm32) · [Universal README](https://github.com/Dirix24/Kernel-NC/tree/main) · [Development](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Evidence and downloads](../../docs/evidencias-universal.md) · [License](../../COPYING)
