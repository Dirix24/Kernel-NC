# Kernel-NC amd64

x86-64 Intel y AMD. Perfil Debian firmado. Consulta las pruebas y la recuperación en el README principal.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

## Verificación

El [informe del ASUS X550LC](../../docs/asus-x550lc-amd64.md) registra el control HDA de RC2 y la comparación con Debian. El [PR #45](https://github.com/Dirix24/Kernel-NC/pull/45) prepara un candidato RC3 diferenciado.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).

## English

AMD64 Debian packages and a secure profile. RC3 CI verified OVMF Secure Boot, lockdown, module signing, virtual HDA and Debian recovery. The four-vCPU Live boot hit an intermittent RCU stall. A visible desktop and physical ASUS audio remain pending.

From the repository root, build with `scripts/build secure-deb` after installing the dependencies in the [build guide](../../docs/guia.md). Verify the SHA-256 manifest before use. Verify the signed profile and package manifest. Install only in a test environment first and keep the previous Debian kernel and boot entry. Linux drivers are selected through the module and firmware infrastructure.

[Platform branch](https://github.com/Dirix24/Kernel-NC/tree/amd64) · [Universal README](https://github.com/Dirix24/Kernel-NC/tree/main) · [Development](https://github.com/Dirix24/Kernel-NC/tree/develop) · [Evidence and downloads](../../docs/evidencias-universal.md) · [License](../../COPYING)
