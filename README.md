# Kernel-NC Universal · RISC-V 64 · QEMU virt

[Español](#español) · [English](#english) · [main](https://github.com/Dirix24/Kernel-NC/tree/main) · [develop](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Descargas / Releases](https://github.com/Dirix24/Kernel-NC/releases)

## Español

Esta rama conserva solo el perfil `riscv64` bajo `architectures/`, con la verificación de Linux upstream, la compilación, las pruebas y CI de su plataforma. Usa Ubuntu 24.04 con `gcc-riscv64-linux-gnu` y ejecuta `scripts/build-cross riscv64 DIRECTORIO_NUEVO`. La imagen de salida es Image. Consulta la [guía de compilación, instalación de prueba y arranque](docs/guia.md).

Las pruebas anteriores cubren CPU, memoria, ext4, red y módulos en QEMU. La compatibilidad física y la distribución firmada siguen pendientes. Consulta los detalles de CPU, firmware y arranque en la [guía de plataforma](architectures/riscv64/README.md) y los hashes del artefacto histórico en la [matriz de evidencias](docs/evidencias-universal.md).

## English

This branch keeps the `riscv64` profile under `architectures/`, with upstream Linux verification, the build entry point, fixtures and CI for this platform. Use Ubuntu 24.04 with `gcc-riscv64-linux-gnu` and run `scripts/build-cross riscv64 NEW_DIRECTORY`. The output image is Image. See the [build, test installation and boot guide](docs/guia.md).

Earlier QEMU checks covered CPU, memory, ext4, networking and modules. Hardware compatibility and signed distribution remain pending. See the [platform guide](architectures/riscv64/README.md) for CPU, firmware and boot details and the [evidence matrix](docs/evidencias-universal.md) for historical artifact hashes.

[Sincronización / Synchronization](docs/ramas.md) · [Seguridad / Security](SECURITY.md) · [GPLv2](COPYING)
