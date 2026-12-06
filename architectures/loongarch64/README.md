# Kernel-NC loongarch64

Perfil experimental LoongArch64 con firmware EFI virtual.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Primer perfil de QEMU virt

Construye desde Debian 13 con `gcc-loongarch64-linux-gnu` y `scripts/build-cross loongarch64 DIRECTORIO_NUEVO`. Image es una imagen EFI comprimida. CI usa la CPU la464 y el firmware independiente `qemu-efi-loongarch64` de Debian, cuya huella queda registrada. Se requiere una cadena de confianza autorizada para pruebas futuras de Secure Boot. El kernel LoongArch 6.12 no expone en este perfil la opción de Kconfig `STRICT_KERNEL_RWX`. Quedan pendientes la validación del hardware y las pruebas de seguridad específicas.

## Verificación

El perfil `virt` con EFI ya pasó dos vCPU, memoria, ext4, eco TCP VirtIO y carga de `veth` en QEMU.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).

## English

Uses loongarch64-linux-gnu, la464 and Debian EFI firmware. Image is a compressed EFI image.

From the repository root, build with `scripts/build-cross loongarch64 NEW_DIRECTORY` after installing the dependencies in the [build guide](../../docs/guia.md). Verify the SHA-256 manifest before use. The cross profile passed two-vCPU, memory, ext4, VirtIO TCP and module checks in QEMU. Use the architecture-specific image and modules with the matching firmware and bootloader. Physical and secure distribution validation remain pending.

[Platform branch](https://github.com/Dirix24/Kernel-NC/tree/loongarch64) · [Universal README](https://github.com/Dirix24/Kernel-NC/tree/main) · [Development](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Evidence and downloads](../../docs/evidencias-universal.md) · [License](../../COPYING)
