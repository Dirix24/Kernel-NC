# Evidencias de aceptación AMD64

## Artefactos identificados

| Perfil | Commit | SHA-256 del paquete Debian de imagen | Evidencia |
| --- | --- | --- | --- |
| Alpha 3 integrado | `a73136119178428e31c30b54164472bb495aa223` | `f275e276424c0b0323d39b3f514e2187ba86b990d18e51a6e24d5cfc227dc550` | [Compilación de main](https://github.com/Dirix24/Kernel-NC/actions/runs/47307836218) |
| Perfil seguro experimental | `8175f3f1c90d38826e9882b00275171f3d2cd565` | `6d08d97206836d4911b3836ae15d123c8ca09f6c5e295a2aa3d4dd18d603c136` | [PR #14](https://github.com/Dirix24/Kernel-NC/pull/14), [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47308224389) |
| Beta Candidate AMD64 `6.12.120-0.1.0~beta1.secure1` | `973307ef6c5affd4350e41cc670106344cf13ca1` | `e150a252bf5ba3c1ece7cfbf42e21a7b2c6d18f5c0a18735e46a7e77617c02cf` | [Artefacto del PR #18](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513/artifacts/15831283466) |

El candidato se compiló desde el commit de fusión de CI mostrado en la tabla. La cabeza del PR es `b56fca6ca85e1c90ee1cc60f9ee5296832aafbf2`. La reproducibilidad byte a byte corresponde al perfil estándar Alpha 3.1. El perfil seguro genera una clave efímera nueva en cada build.

## Matriz de aceptación

| Comprobación | Estado | Evidencia |
| --- | --- | --- |
| Kconfig, firma upstream, manifiestos y dependencias de Alpha 3 | Aprobado | 67 requisitos, siete integrados y dieciséis módulos auditados. [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47307836218) |
| VirtIO, ext4, red, memoria, BPF y cinco perfiles de VM de Alpha 3 | Aprobado | Incluye NVMe, SATA, USB, Ethernet y suspensión S3 según el perfil. [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47307836218) |
| UEFI Live y recuperación Debian de Alpha 3 | Aprobado | [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47307836218) |
| Negativos de paquete y Secure Boot de Alpha 3 | Aprobado | Los dos trabajos consumieron el artefacto `kernel-nc-amd64-universal` de la misma compilación integrada. [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47307836218) |
| Recompilación independiente de Alpha 3 | Bloqueado | Ambos runners usaron Ubuntu 24.04, imagen `20261129.29.1`, y el mismo commit. Coinciden `.config`, `bzImage`, `linux-image` y `linux-libc-dev`. Las huellas del paquete de cabeceras fueron `ed28c29cbc35bc93d40c0d673850b1d1681a402fe3dc9896a593d07dd77f6d2f` y `e511e754d7d1c7b2f9ee2251855f053106db372698a6e9ff8fe9cf6b559a32f7`. Las cabeceras difieren en `tools/objtool/objtool` y `DEBIAN/md5sums`. DWARF conserva el directorio de compilación. [Recompilación](https://github.com/Dirix24/Kernel-NC/actions/runs/47308545322) |
| Corrección de reproducibilidad en Alpha 3.1 | Aprobado | El mismo commit produjo dos copias idénticas de la configuración, `bzImage` y los tres paquetes Debian. [Registro de comparación](https://github.com/Dirix24/Kernel-NC/actions/runs/47311200066/artifacts/15831424941) |
| Resistencia de dos horas de Alpha 3 | Aprobado | CPU, memoria, NVMe y red completaron 7.201 segundos con QEMU 8.2.2 y el detector RCU activo. [Registros y manifiesto](https://github.com/Dirix24/Kernel-NC/actions/runs/47308545322/artifacts/15839013694) |
| Beta Candidate AMD64 | Aprobado en VM | La misma imagen pasó los negativos de paquete, OVMF, Lockdown, firma de módulos, la matriz virtual, UEFI Live y la recuperación Debian. CPU, memoria, NVMe y red completaron 7.201 segundos. [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513), [resistencia](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513/artifacts/15840406829) |
| Secure Boot, lockdown y firma de módulos del perfil seguro | Aprobado | OVMF arrancó la UKI autorizada y rechazó la ajena. El invitado comprobó modo integridad, rechazo de rebaja, carga del módulo de confianza y errores de clave para módulos sin firma o de otra clave. Los 57 módulos empaquetados declaran firma SHA-256. [Registros de CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47308224389) |
| Matriz de E/S, UEFI Live y recuperación Debian del perfil seguro | Aprobado | [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47308224389) |
| Intel y AMD físicos con cadena de arranque autorizada | Bloqueado | Hace falta acceso a los equipos y a una cadena de confianza autorizada. [Procedimiento e inventario de solo lectura](pruebas-fisicas-amd64.md) |

El aviso RCU previo permanece abierto. La evidencia se conserva en la [guía de pruebas físicas](pruebas-fisicas-amd64.md). El kernel Debian de recuperación se prueba en UEFI convencional. Su arranque bajo la política Secure Boot del equipo real forma parte de la sesión física.
