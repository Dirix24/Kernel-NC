# Kernel-NC powerpc

Perfil experimental POWER little-endian para pSeries.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Primer perfil de CI

El perfil en desarrollo usa POWER little-endian con pSeries. Construye desde Debian 13 con `gcc-powerpc64le-linux-gnu` y `scripts/build-cross powerpc DIRECTORIO_NUEVO`. El archivo Image es un ELF vmlinux para pSeries. El trabajo de CI usa QEMU, Open Firmware y una consola hvc0. Quedan pendientes el funcionamiento con dispositivos reales, otras variantes PowerPC y la política de distribución firmada.

## Verificación

El perfil ppc64le pSeries ya pasó dos vCPU, memoria, ext4, eco TCP VirtIO y carga de `nf_log_syslog` en QEMU.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).

## English

Uses powerpc64le-linux-gnu with Open Firmware. Image is a vmlinux ELF.

From the repository root, build with `scripts/build-cross powerpc NEW_DIRECTORY` after installing the dependencies in the [build guide](../../docs/guia.md). Verify the SHA-256 manifest before use. The cross profile passed two-vCPU, memory, ext4, VirtIO TCP and module checks in QEMU. Use the architecture-specific image and modules with the matching firmware and bootloader. Physical and secure distribution validation remain pending.

[Platform branch](https://github.com/Dirix24/Kernel-NC/tree/powerpc) · [Universal README](https://github.com/Dirix24/Kernel-NC/tree/main) · [Development](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Evidence and downloads](../../docs/evidencias-universal.md) · [License](../../COPYING)
