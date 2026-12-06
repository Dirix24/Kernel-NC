# Kernel-NC riscv64

RISC-V de 64 bits. Perfil QEMU virt con OpenSBI y compilador riscv64-linux-gnu. Las placas requieren firmware y DTB compatibles.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Verificación

Se aprobaron dos vCPU, memoria, ext4, eco TCP VirtIO y `veth` sobre la imagen ya compilada.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).

## English

Uses OpenSBI and riscv64-linux-gnu. Check firmware and DTB support for the target board.

From the repository root, build with `scripts/build-cross riscv64 NEW_DIRECTORY` after installing the dependencies in the [build guide](../../docs/guia.md). Verify the SHA-256 manifest before use. The cross profile passed two-vCPU, memory, ext4, VirtIO TCP and module checks in QEMU. Use the architecture-specific image and modules with the matching firmware and bootloader. Physical and secure distribution validation remain pending.

[Platform branch](https://github.com/Dirix24/Kernel-NC/tree/riscv64) · [Universal README](https://github.com/Dirix24/Kernel-NC/tree/main) · [Development](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Evidence and downloads](../../docs/evidencias-universal.md) · [License](../../COPYING)
