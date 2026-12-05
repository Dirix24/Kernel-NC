# Kernel-NC Universal

Kernel-NC Universal comparte la base Linux LTS y las herramientas, con binarios independientes por plataforma. Consulta la [matriz de arquitecturas y estados](docs/arquitecturas.md), las pautas para [contribuir](CONTRIBUTING.md) y el [canal de seguridad](SECURITY.md). La futura integración con Ruist OS sigue pendiente.

Kernel-NC es una variante experimental de Linux mantenida por Dirix24. Su objetivo es ofrecer un kernel verificable para medios Live y sistemas instalables, con control explícito de la configuración, los módulos, el arranque y la recuperación. AMD64 dispone de paquetes Debian y una ruta de recuperación. ARM64 y RISC-V tienen compilaciones experimentales independientes para QEMU. El código upstream se descarga y verifica antes de compilar.

## Arquitectura

| Ruta | Función |
| --- | --- |
| `upstream/` | Versión, huella y manifiesto de Linux |
| `architectures/` | Configuración y guía de cada plataforma |
| `profiles/` | Perfil Universal y selección del modo de CI |
| `scripts/`, `tests/` | Compilación, auditoría de paquetes, pruebas de VM y diagnóstico |
| `.github/workflows/` | Compilación segura y artefactos de CI |

## Estado por arquitectura

| Plataforma | Evidencia actual |
| --- | --- |
| [AMD64](architectures/amd64/README.md) | Paquetes Debian, regresión QEMU y primer arranque físico de una ISO experimental en ASUS X550LC. |
| [ARM64](architectures/arm64/README.md) | Image y módulos compilados, manifiesto verificado y arranque en QEMU virt. |
| [RISC-V 64](architectures/riscv64/README.md) | Image y módulos compilados, manifiesto verificado y arranque en QEMU virt. |
| [x86 32](architectures/x86/README.md), [ARM32](architectures/arm32/README.md) | Compilación cruzada y arranque básico aprobados en QEMU. |
| [POWER](architectures/powerpc/README.md), [LoongArch64](architectures/loongarch64/README.md) | Compilación, arranque y pruebas funcionales aprobados en QEMU. |

[Artefactos y pruebas por arquitectura](docs/arquitecturas.md)

## Estado de AMD64

[RC1 AMD64](https://github.com/Dirix24/Kernel-NC/releases/tag/v0.1.0-rc1-amd64) es una prerelease de laboratorio basada en Linux 6.12.120 LTS. Su paquete de imagen corresponde al commit `973307ef6c5affd4350e41cc670106344cf13ca1` y al SHA-256 `e150a252bf5ba3c1ece7cfbf42e21a7b2c6d18f5c0a18735e46a7e77617c02cf`. La prueba prolongada de RC1 alcanzó 7.201 segundos en CPU, memoria, NVMe y red. Las compilaciones seguras de CI generan claves efímeras y se identifican por su propio commit y manifiesto. [CI y resistencias de RC1](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513)

El perfil seguro exige módulos firmados y Lockdown en modo integridad. CI comprueba UEFI Live, recuperación Debian, cinco perfiles virtuales, Secure Boot en OVMF, firmas de módulos y la rotación y revocación EFI de laboratorio. La cobertura de controladores incluye VirtIO, almacenamiento NVMe, SATA y USB, y dispositivos de red, gráficos y audio. Distingue el soporte compilado de cada dispositivo realmente probado. [Controladores y firmware](docs/controladores-amd64.md) · [Validación](docs/validacion.md) · [Criterios Stable](docs/aceptacion-stable-amd64.md)

El primer arranque en un ASUS X550LC Intel confirmó la sesión Live y OverlayFS. Quedan la repetición física con las correcciones, la validación en AMD, la recuperación bajo Secure Boot real y la operación de claves de distribución. La incidencia RCU permanece abierta. [Pruebas físicas](docs/pruebas-fisicas-amd64.md) · [Expediente RCU](docs/investigacion-rcu.md)

## Compilar, instalar y recuperar

En un entorno de compilación Debian o Ubuntu AMD64, instala las dependencias descritas en la guía. Usa el perfil seguro de CI con `scripts/build secure-deb` o el perfil estándar con `scripts/build deb`. Verifica `SHA256SUMS` desde el directorio resultante.

Para ARM64 y RISC-V instala el compilador cruzado correspondiente y ejecuta `scripts/build-cross arm64 DIRECTORIO_NUEVO` o `scripts/build-cross riscv64 DIRECTORIO_NUEVO`. El resultado incluye Image, módulos y manifiesto por plataforma. `scripts/architecture` identifica el kernel anfitrión y `scripts/architecture --check-deb PAQUETE` comprueba la arquitectura Debian antes de instalar. La detección de dispositivos usa modalias, udev y el cargador de firmware de Linux.

Para instalar, empieza con una VM desechable y simula la instalación del paquete de imagen con `apt -s install ./linux-image-*.deb`. Conserva la entrada y el kernel Debian anterior. Para recuperar, selecciónalo desde el menú de arranque y verifica la versión con `uname -r` antes de retirar Kernel-NC. El arranque físico con Secure Boot requiere una UKI firmada por una clave autorizada por el operador. [Dependencias y comandos](docs/guia.md) · [Instalación, Secure Boot y recuperación](docs/release-candidate-amd64.md) · [Versiones publicadas](https://github.com/Dirix24/Kernel-NC/releases)

## Integración experimental con MAJIX OS

La primera prueba usa una copia independiente llamada `MAJIX-OS-Kernel-NC-Test`. El objetivo es arrancar la sesión Live de MAJIX con el kernel AMD64 seguro de `main`, sus módulos y el firmware de la distribución. El kernel Debian de origen queda como opción de recuperación. [Requisitos de ISO Live e instalable](docs/medios-live.md)

La nueva ISO experimental RC2 conserva la recuperación Debian y añade `mokutil`. Se verificó en QEMU el arranque, la lectura de xattrs de SquashFS y la recuperación. Su prueba física sigue pendiente. La [prerelease AMD64 RC2](https://github.com/Dirix24/Kernel-NC/releases/tag/v0.1.0-rc2-amd64) publica el paquete exacto del [ensayo de 7.201 segundos](https://github.com/Dirix24/Kernel-NC/actions/runs/47510799204). Descarga los adjuntos junto con `SHA256SUMS.download` y ejecuta `sha256sum --strict -c SHA256SUMS.download` desde el directorio de descargas. [Hoja de ruta](ROADMAP.md) · [Historial](CHANGELOG.md)

Los scripts y configuraciones de Kernel-NC se distribuyen bajo GPL-2.0-only. Linux y sus componentes conservan sus licencias y créditos originales. Véanse [COPYING](COPYING) y los archivos SPDX y LICENSES del árbol upstream.

## Evidencias por arquitectura

La [matriz de validación Universal](docs/evidencias-universal.md) enlaza las ejecuciones y los SHA-256 de los artefactos comprobados. POWER y LoongArch64 tienen resultados funcionales virtuales y requieren validación física.

[Diagnóstico físico AMD64 y estado del audio en ASUS](docs/asus-x550lc-amd64.md).
