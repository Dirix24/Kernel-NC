# Kernel-NC Universal · x86-64 Intel/AMD

Paquetes Debian AMD64 y perfil seguro. El CI de RC3 verificó Secure Boot con OVMF, Lockdown, firma de módulos, HDA virtual y recuperación Debian. La raíz Live con cuatro vCPU registró un bloqueo RCU intermitente; faltan un escritorio visible y audio físico del ASUS.

AMD64 Debian packages and a secure profile. RC3 CI verified OVMF Secure Boot, lockdown, module signing, virtual HDA and Debian recovery. The four-vCPU Live boot hit an intermittent RCU stall. A visible desktop and physical ASUS audio remain pending.

[Guía específica / Platform guide](architectures/amd64/README.md) · [main](https://github.com/Dirix24/Kernel-NC/tree/main) · [develop](https://github.com/Dirix24/Kernel-NC/tree/develop)

[Español](#español) · [English](#english) · [Descargas / Releases](https://github.com/Dirix24/Kernel-NC/releases)

## Español

Kernel-NC Universal es un proyecto experimental de Dirix24 basado en Linux 6.12.120 LTS. Comparte herramientas, verificaciones y perfiles de seguridad. Cada arquitectura tiene su propio binario, módulos y requisitos de arranque. El proyecto prepara kernels auditables que MAJIX OS, Ruist OS y otras distribuciones compatibles pueden integrar en sistemas Live e instalables. Kernel-NC es el núcleo modular, no un sistema operativo completo. Es independiente de la distribución, de KDE Plasma y de cualquier interfaz gráfica o aplicación.

AMD64 ofrece paquetes Debian y pruebas de almacenamiento, red, controladores gráficos y audio, UEFI y recuperación. RC1 y RC2 son prereleases de laboratorio. RC3 está retenida: aprobó dos horas sobre el paquete exacto y los controles mínimos TCG/KVM, mientras siguen abiertas la incidencia RCU en la ISO completa, el escritorio visible y el audio físico. Los otros seis perfiles compilaron y superaron pruebas de CPU, memoria, ext4, red y módulos en QEMU. Su validación física y sus políticas de distribución firmada tienen alcance propio. [Matriz de evidencias](docs/evidencias-universal.md) · [RC3](docs/rc3-amd64-evidencias.md) · [RCU](docs/investigacion-rcu.md)

Usa `scripts/build secure-deb` para AMD64 o `scripts/build-cross ARQUITECTURA DIRECTORIO_NUEVO` para los perfiles cruzados. Verifica los manifiestos antes de extraer o instalar. Prueba los paquetes AMD64 en una VM, conserva el kernel Debian anterior y verifica la cadena de arranque autorizada por el operador. Los firmantes de CI son de laboratorio. El firmware se obtiene de la distribución con sus licencias. [Compilación](docs/guia.md) · [Instalación y recuperación](docs/release-candidate-amd64.md) · [Controladores](docs/controladores-amd64.md) · [Integración Live](docs/integracion-distribuciones.md)

## English

Kernel-NC Universal is an experimental Dirix24 project based on Linux 6.12.120 LTS. It shares build tools, validation and security profiles across platforms. Each architecture has its own binary, modules and boot requirements. MAJIX OS, Ruist OS and other compatible distributions can use it as an auditable kernel for live and installable systems. Kernel-NC is the modular kernel component, not a complete operating system. It is independent of distributions, KDE Plasma and other desktops or applications.

AMD64 provides Debian packages and virtual storage, network, graphics, audio, UEFI and recovery coverage. RC1 and RC2 are laboratory prereleases. RC3 is on hold after the exact package passed two hours of endurance and minimal TCG/KVM controls. The full Live ISO RCU incident, visible desktop and physical audio remain open. The six other profiles passed QEMU build, boot, CPU, memory, ext4, networking and module checks. Physical compatibility and signed distribution remain platform-specific. [Evidence matrix](docs/evidencias-universal.md) · [RC3 evidence](docs/rc3-amd64-evidencias.md)

Use `scripts/build secure-deb` for AMD64 or `scripts/build-cross ARCH NEW_DIRECTORY` for the cross profiles. Verify the SHA-256 manifest before extraction or installation. Trial AMD64 packages in a disposable VM, retain the previous Debian boot entry and use an operator-authorized boot chain. CI signing keys are for laboratory validation. Obtain firmware through the distribution under its applicable licenses. [Build guide](docs/guia.md) · [Installation and recovery](docs/release-candidate-amd64.md) · [Drivers](docs/controladores-amd64.md)

Consulta la [estructura y el alcance de compatibilidad / repository layout and compatibility scope](docs/estructura.md).

## Ramas y perfiles / Branches and profiles

| Rama / Branch | Guía / Guide |
| --- | --- |
| [`main`](https://github.com/Dirix24/Kernel-NC/tree/main) | Árbol universal / Universal integration |
| [`develop`](https://github.com/Dirix24/Kernel-NC/tree/develop) | Desarrollo general / General development |
| [`amd64`](https://github.com/Dirix24/Kernel-NC/tree/amd64) | [x86-64 Intel/AMD](architectures/amd64/README.md) |
| [`arm64`](https://github.com/Dirix24/Kernel-NC/tree/arm64) | [AArch64 / QEMU virt](architectures/arm64/README.md) |
| [`riscv64`](https://github.com/Dirix24/Kernel-NC/tree/riscv64) | [RISC-V 64 / QEMU virt](architectures/riscv64/README.md) |
| [`x86`](https://github.com/Dirix24/Kernel-NC/tree/x86) | [i686 / QEMU pc](architectures/x86/README.md) |
| [`arm32`](https://github.com/Dirix24/Kernel-NC/tree/arm32) | [ARMv7 hard-float / QEMU virt](architectures/arm32/README.md) |
| [`powerpc`](https://github.com/Dirix24/Kernel-NC/tree/powerpc) | [POWER ppc64le / pSeries](architectures/powerpc/README.md) |
| [`loongarch64`](https://github.com/Dirix24/Kernel-NC/tree/loongarch64) | [LoongArch64 / QEMU virt](architectures/loongarch64/README.md) |

[Flujo de ramas / Branch workflow](docs/ramas.md) · [Contribuciones / Contributing](CONTRIBUTING.md) · [Seguridad / Security](SECURITY.md) · [Historial / Changelog](CHANGELOG.md) · [Hoja de ruta / Roadmap](ROADMAP.md)

El proyecto publica scripts y configuraciones bajo GPL-2.0-only. Linux y el firmware conservan sus licencias y atribuciones. / Project scripts and configurations use GPL-2.0-only. Linux and firmware retain their respective licenses and attributions. [COPYING](COPYING) · [Manifiestos / Checksums](docs/manifiestos-universal.md)
