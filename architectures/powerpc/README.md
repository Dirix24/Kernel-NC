# Kernel-NC powerpc

Perfil experimental POWER little-endian para pSeries.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Primer perfil de CI

El perfil en desarrollo usa POWER little-endian con pSeries. Construye desde Debian 13 con `gcc-powerpc64le-linux-gnu` y `scripts/build-cross powerpc DIRECTORIO_NUEVO`. El archivo Image es un ELF vmlinux para pSeries. El trabajo de CI usa QEMU, Open Firmware y una consola hvc0. Quedan pendientes el funcionamiento con dispositivos reales, otras variantes PowerPC y la política de distribución firmada.

## Verificación

El perfil ppc64le pSeries ya pasó dos vCPU, memoria, ext4, eco TCP VirtIO y carga de `nf_log_syslog` en QEMU.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).
