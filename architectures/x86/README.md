# Kernel-NC x86

x86 de 32 bits. La CPU mínima y la política PAE del perfil distribuible siguen pendientes.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

El primer perfil x86 usa i386_defconfig, una CPU virtual i686 con ACPI y QEMU pc. Usa `scripts/build-cross x86 DIRECTORIO_NUEVO` con `i686-linux-gnu-gcc`. El archivo Image de salida contiene un bzImage para BIOS. El soporte de estaciones físicas y la CPU mínima de distribución requieren pruebas propias.

## Verificación

Se aprobaron dos vCPU, memoria, ext4, eco TCP VirtIO y `nf_log_syslog` sobre la imagen i686 ya compilada.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).

## English

Uses i686-linux-gnu and a BIOS bzImage stored as Image. Minimum CPU and physical validation remain pending.

From the repository root, build with `scripts/build-cross x86 NEW_DIRECTORY` after installing the dependencies in the [build guide](../../docs/guia.md). Verify the SHA-256 manifest before use. The cross profile passed two-vCPU, memory, ext4, VirtIO TCP and module checks in QEMU. Use the architecture-specific image and modules with the matching firmware and bootloader. Physical and secure distribution validation remain pending.

[Platform branch](https://github.com/Dirix24/Kernel-NC/tree/x86) · [Universal README](https://github.com/Dirix24/Kernel-NC/tree/main) · [Development](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Evidence and downloads](../../docs/evidencias-universal.md) · [License](../../COPYING)
