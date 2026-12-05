# Kernel-NC powerpc

PowerPC y POWER. Pendiente. Definir perfiles y distinguir 32 bits, ppc64 y ppc64le, así como su firmware.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Primer perfil de CI

El perfil en desarrollo usa POWER little-endian con pSeries. Construye desde Debian 13 con `gcc-powerpc64le-linux-gnu` y `scripts/build-cross powerpc DIRECTORIO_NUEVO`. El archivo Image es un ELF vmlinux para pSeries. El trabajo de CI usa QEMU, Open Firmware y una consola hvc0. Quedan pendientes el funcionamiento con dispositivos reales, otras variantes PowerPC y la política de distribución firmada.
