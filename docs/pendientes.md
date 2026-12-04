# Validación pendiente de Kernel-NC Alpha

## Integración AMD64

Los PR #1 a #5 se integran en una rama a partir de `main`. El flujo AMD64 Universal construye y empaqueta una sola configuración. La imagen y el paquete se verifican con SHA-256 antes de las pruebas dependientes. El registro `kconfig.log` enumera las opciones de los tres fragmentos que conserva `olddefconfig`.

| Evidencia | Criterio |
| --- | --- |
| `kernel-nc-amd64-universal` | Configuración efectiva, versión y firma upstream, igualdad de la imagen con el `.deb`, memoria, política BPF, carga de VirtIO, ext4 y red. |
| `bzImage.soak-qemu.log` | Cuatro cargas concurrentes durante al menos 180 segundos de tiempo monotónico del invitado en CI. Cada carga informa su número de iteraciones y duración. |
| `amd64-live-validation` | UEFI con OVMF, montaje de ISO 9660, lectura de SquashFS y escritura aislada por OverlayFS. |
| `kernel-nc-debian-recovery` | Instalación, arranque del paquete, control UDP y bloqueo en una unidad con `IPAddressDeny=any`, vuelta al kernel Debian y retirada. |

La prueba prolongada acepta entre 60 y 14400 segundos mediante `KERNEL_NC_SOAK_SECONDS` al ejecutar `scripts/smoke` con el paquete y la sonda de memoria estática. Registra el hash de una carga determinista, verifica SHA-256 en CPU, repite asignación y copia en escritura en memoria, escribe y relee la carga ext4 tras desmontarla y prueba ICMP sobre VirtIO. El límite global de QEMU es la duración solicitada más 600 segundos. Las iteraciones dependen de la velocidad de la VM y sirven como evidencia de actividad, sin establecer una métrica de rendimiento.

La [matriz AMD64](compatibilidad-amd64.md) registra las familias de controladores, las carencias de firmware y los criterios por equipo. El trabajo `endurance` amplía el ensayo de CI a dos horas y conserva los registros de progreso.

La [guía de pruebas físicas AMD64](pruebas-fisicas-amd64.md) incluye inventario en solo lectura, criterios de recuperación y la investigación de los avisos RCU.

## Siguientes etapas

| Prioridad | Tarea | Criterio de aceptación |
| --- | --- | --- |
| 1 | Validar AMD64 en hardware físico | Arrancar por UEFI desde USB y comprobar drivers, discos, red, Wi-Fi, suspensión y recuperación. Verificar firmware Realtek y base regulatoria firmada con dispositivos reales. |
| 2 | Ampliar la estabilidad | Repetir las cargas durante periodos de varias horas en hardware. Registrar temperatura, presión de memoria, fallos de E/S y pérdida de red bajo carga. |
| 3 | Ampliar arquitectura | Preparar compilación, arranque y pruebas en ARM64 y RISC-V antes de anunciar compatibilidad. |
| 4 | Preparar medios distribuibles | Validar la integración de firmware, Secure Boot y actualización y recuperación en el sistema que consumirá el kernel. |

Las comprobaciones de QEMU cubren el perfil AMD64 Universal y el hardware virtual de la prueba. Kernel-NC se mantiene en Alpha.

Los [criterios para Beta AMD64](beta-amd64.md) incluyen trazabilidad del paquete, resistencia, firma EFI y validación física.
