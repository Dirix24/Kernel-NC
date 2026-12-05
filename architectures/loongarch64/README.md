# Kernel-NC loongarch64

LoongArch de 64 bits. Pendiente. Validar toolchain, firmware y arranque QEMU antes de definir el perfil distribuible.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Primer perfil de QEMU virt

Construye desde Debian 13 con `gcc-loongarch64-linux-gnu` y `scripts/build-cross loongarch64 DIRECTORIO_NUEVO`. Image es una imagen EFI comprimida. CI usa la CPU la464 y el firmware independiente `qemu-efi-loongarch64` de Debian, cuya huella queda registrada. Se requiere una cadena de confianza autorizada para pruebas futuras de Secure Boot. El kernel LoongArch 6.12 no expone en este perfil la opción de Kconfig `STRICT_KERNEL_RWX`. Quedan pendientes la validación del hardware y las pruebas de seguridad específicas.
