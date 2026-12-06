# Kernel-NC arm64

AArch64. Perfil QEMU virt con cortex-a57 y compilador aarch64-linux-gnu. Las placas requieren DTB y firmware específicos.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Verificación

Se aprobaron dos vCPU, memoria, ext4, eco TCP VirtIO y `veth` sobre la imagen ya compilada.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).

## English

Uses Cortex-A57 and aarch64-linux-gnu. Physical boards require matching firmware and a DTB.

From the repository root, build with `scripts/build-cross arm64 NEW_DIRECTORY` after installing the dependencies in the [build guide](../../docs/guia.md). Verify the SHA-256 manifest before use. The cross profile passed two-vCPU, memory, ext4, VirtIO TCP and module checks in QEMU. Use the architecture-specific image and modules with the matching firmware and bootloader. Physical and secure distribution validation remain pending.

[Platform branch](https://github.com/Dirix24/Kernel-NC/tree/arm64) · [Universal README](https://github.com/Dirix24/Kernel-NC/tree/main) · [Development](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Evidence and downloads](../../docs/evidencias-universal.md) · [License](../../COPYING)
