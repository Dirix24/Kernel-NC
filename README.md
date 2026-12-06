# Kernel-NC Universal · POWER ppc64le · pSeries

[Español](#español) · [English](#english) · [main](https://github.com/Dirix24/Kernel-NC/tree/main) · [develop](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Descargas / Releases](https://github.com/Dirix24/Kernel-NC/releases)

## Español

Esta rama conserva solo el perfil `powerpc` bajo `architectures/`, con la verificación de Linux upstream, la compilación, las pruebas y CI de su plataforma. Usa Debian 13 con `gcc-powerpc64le-linux-gnu` y ejecuta `scripts/build-cross powerpc DIRECTORIO_NUEVO`. La imagen de salida es vmlinux ELF. Consulta la [guía de compilación, instalación de prueba y arranque](docs/guia.md).

Las pruebas anteriores cubren CPU, memoria, ext4, red y módulos en QEMU. La compatibilidad física y la distribución firmada siguen pendientes. Consulta los detalles de CPU, firmware y arranque en la [guía de plataforma](architectures/powerpc/README.md) y los hashes del artefacto histórico en la [matriz de evidencias](docs/evidencias-universal.md).

## English

This branch keeps the `powerpc` profile under `architectures/`, with upstream Linux verification, the build entry point, fixtures and CI for this platform. Use Debian 13 with `gcc-powerpc64le-linux-gnu` and run `scripts/build-cross powerpc NEW_DIRECTORY`. The output image is vmlinux ELF. See the [build, test installation and boot guide](docs/guia.md).

Earlier QEMU checks covered CPU, memory, ext4, networking and modules. Hardware compatibility and signed distribution remain pending. See the [platform guide](architectures/powerpc/README.md) for CPU, firmware and boot details and the [evidence matrix](docs/evidencias-universal.md) for historical artifact hashes.

[Sincronización / Synchronization](docs/ramas.md) · [Seguridad / Security](SECURITY.md) · [GPLv2](COPYING)
