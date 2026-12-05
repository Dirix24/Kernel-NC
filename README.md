# Kernel-NC

Kernel-NC Universal comparte la base Linux LTS y las herramientas, con binarios independientes por plataforma. Consulta la [matriz de arquitecturas y estados](docs/arquitecturas.md), las pautas para [contribuir](CONTRIBUTING.md) y el [canal de seguridad](SECURITY.md). La futura integración con Ruist OS sigue pendiente.

Kernel-NC es una variante experimental de Linux mantenida por Dirix24. Su objetivo es ofrecer un kernel verificable para medios Live y sistemas instalables, con control explícito de la configuración, los módulos, el arranque y la recuperación. AMD64 es el objetivo implementado. El código upstream se descarga y verifica antes de compilar.

## Arquitectura

| Ruta | Función |
| --- | --- |
| `upstream/` | Versión, huella y manifiesto de Linux |
| `architectures/amd64/` | Configuración base, dispositivos y protecciones AMD64 |
| `profiles/` | Perfil Universal y selección del modo de CI |
| `scripts/`, `tests/` | Compilación, auditoría de paquetes, pruebas de VM y diagnóstico |
| `.github/workflows/` | Compilación segura y artefactos de CI |

## Estado de AMD64

[RC1 AMD64](https://github.com/Dirix24/Kernel-NC/releases/tag/v0.1.0-rc1-amd64) es una prerelease de laboratorio basada en Linux 6.12.120 LTS. Su paquete de imagen corresponde al commit `973307ef6c5affd4350e41cc670106344cf13ca1` y al SHA-256 `e150a252bf5ba3c1ece7cfbf42e21a7b2c6d18f5c0a18735e46a7e77617c02cf`. La prueba prolongada de RC1 alcanzó 7.201 segundos en CPU, memoria, NVMe y red. Las compilaciones seguras de CI generan claves efímeras y se identifican por su propio commit y manifiesto. [CI y resistencias de RC1](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513)

El perfil seguro exige módulos firmados y Lockdown en modo integridad. CI comprueba UEFI Live, recuperación Debian, cinco perfiles virtuales, Secure Boot en OVMF, firmas de módulos y la rotación y revocación EFI de laboratorio. La cobertura de controladores incluye VirtIO, almacenamiento NVMe, SATA y USB, y dispositivos de red, gráficos y audio. Distingue el soporte compilado de cada dispositivo realmente probado. [Controladores y firmware](docs/controladores-amd64.md) · [Validación](docs/validacion.md) · [Criterios Stable](docs/aceptacion-stable-amd64.md)

Faltan registros físicos Intel y AMD, recuperación con Secure Boot real y operación de claves de distribución. La incidencia RCU permanece abierta. [Pruebas físicas](docs/pruebas-fisicas-amd64.md) · [Expediente RCU](docs/investigacion-rcu.md)

## Compilar, instalar y recuperar

En un entorno de compilación Debian o Ubuntu AMD64, instala las dependencias descritas en la guía. Usa el perfil seguro de CI con `scripts/build secure-deb` o el perfil estándar con `scripts/build deb`. Verifica `SHA256SUMS` desde el directorio resultante.

Para instalar, empieza con una VM desechable y simula la instalación del paquete de imagen con `apt -s install ./linux-image-*.deb`. Conserva la entrada y el kernel Debian anterior. Para recuperar, selecciónalo desde el menú de arranque y verifica la versión con `uname -r` antes de retirar Kernel-NC. El arranque físico con Secure Boot requiere una UKI firmada por una clave autorizada por el operador. [Dependencias y comandos](docs/guia.md) · [Instalación, Secure Boot y recuperación](docs/release-candidate-amd64.md) · [Versiones publicadas](https://github.com/Dirix24/Kernel-NC/releases)

## Integración experimental con MAJIX OS

La primera prueba usa una copia independiente llamada `MAJIX-OS-Kernel-NC-Test`. El objetivo es arrancar la sesión Live de MAJIX con el kernel AMD64 seguro de `main`, sus módulos y el firmware de la distribución. El kernel Debian de origen queda como opción de recuperación. [Requisitos de ISO Live e instalable](docs/medios-live.md)

ARM64, RISC-V y otras arquitecturas son objetivos pendientes. [Hoja de ruta](ROADMAP.md) · [Historial](CHANGELOG.md)

Los scripts y configuraciones de Kernel-NC se distribuyen bajo GPL-2.0-only. Linux y sus componentes conservan sus licencias y créditos originales. Véanse [COPYING](COPYING) y los archivos SPDX y LICENSES del árbol upstream.
