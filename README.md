# Kernel-NC Universal · x86-64 Intel/AMD

Paquetes Debian AMD64 y perfil seguro. El CI de RC3 verificó Secure Boot con OVMF, Lockdown, firma de módulos, HDA virtual y recuperación Debian. La raíz Live con cuatro vCPU registró un bloqueo RCU intermitente; faltan un escritorio visible y audio físico del ASUS.

AMD64 Debian packages and a secure profile. RC3 CI verified OVMF Secure Boot, lockdown, module signing, virtual HDA and Debian recovery. The four-vCPU Live boot hit an intermittent RCU stall. A visible desktop and physical ASUS audio remain pending.

[Guía específica / Platform guide](architectures/amd64/README.md) · [main](https://github.com/Dirix24/Kernel-NC/tree/main) · [develop](https://github.com/Dirix24/Kernel-NC/tree/develop)

[Español](#español) · [English](#english) · [Descargas / Releases](https://github.com/Dirix24/Kernel-NC/releases)

## Español

Esta rama contiene el perfil AMD64 de Kernel-NC. Incluye la configuración Intel/AMD x86-64, las herramientas Debian y los workflows de arranque, firma y diagnóstico.

Usa Debian o Ubuntu AMD64 con las [dependencias de compilación](docs/guia.md). Ejecuta `scripts/build verify` para comprobar Linux upstream y `scripts/build secure-deb` para preparar los paquetes de laboratorio con firma de módulos y Lockdown. Verifica `SHA256SUMS`. Prueba la instalación y el arranque UEFI en una VM, con una cadena de confianza autorizada y una entrada para el kernel Debian anterior. Consulta [instalación y recuperación](docs/release-candidate-amd64.md) y [controladores y firmware](docs/controladores-amd64.md).

RC3 permanece retenida. Las pruebas publicadas corresponden a los artefactos identificados en el [expediente RC3](docs/rc3-amd64-evidencias.md). La validación física sigue pendiente.

## English

This is the AMD64 profile of Kernel-NC. It includes the Intel/AMD x86-64 configuration, Debian tooling and boot, signing and diagnostic workflows.

Use Debian or Ubuntu AMD64 with the [build dependencies](docs/guia.md). Run `scripts/build verify` to verify upstream Linux and `scripts/build secure-deb` to produce the lab packages with module signing and lockdown. Check `SHA256SUMS`. Test installation and UEFI boot in a VM with an authorized trust chain and a boot entry for the previous Debian kernel. See [installation and recovery](docs/release-candidate-amd64.md) and [drivers and firmware](docs/controladores-amd64.md).

RC3 remains on hold. Earlier results apply to the artifacts identified in the [RC3 evidence record](docs/rc3-amd64-evidencias.md). Physical validation is pending.

[Sincronización / Synchronization](docs/ramas.md) · [Seguridad / Security](SECURITY.md) · [GPLv2](COPYING)
