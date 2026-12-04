# Matriz de compatibilidad AMD64 Alpha 3

El [CI del PR #6](https://github.com/Dirix24/Kernel-NC/actions/runs/47155712120) es la referencia virtual. La configuración efectiva detectó que el driver de almacenamiento NVMe estaba desactivado. Alpha 2 solicita `CONFIG_BLK_DEV_NVME=m` y la matriz añade un disco NVMe emulado. El initramfs del sistema que se instale debe incluir el módulo si el disco raíz lo requiere.

| Familia | Evidencia actual | Criterio en hardware físico | Estado |
| --- | --- | --- | --- |
| Intel y AMD AMD64 | QEMU con 1, 2 y 4 vCPU como configuraciones objetivo | Arrancar en un Intel y un AMD, comprobar SMP, microcódigo, temperatura y avisos MCE/EDAC | Pendiente físico |
| SATA AHCI, NVMe y USB | AHCI, xHCI y USB Storage integrados. NVMe y UAS modulares. Matriz NVMe, SATA, USB y ext4 en QEMU | Arrancar en SATA y NVMe, copiar y releer con hash, comprobar errores de E/S y desconexión USB controlada | Pendiente físico |
| Ethernet | VirtIO y `e1000e` probados en QEMU. `r8169` integrado e `igc` modular en el paquete | Inventariar PCI ID, cargar firmware Realtek cuando corresponda y comprobar enlace y transferencia sostenida | Pendiente físico |
| Wi-Fi y Bluetooth | Módulos Intel, Realtek, MediaTek, Atheros y `btusb` comprobados en el paquete. Debian avisó por `regulatory.db` | Identificar dispositivos y firmware, validar firma de la base regulatoria, asociación y reconexión después de suspensión | Pendiente físico |
| Gráficos y audio | `i915` y HDA Intel integrados. AMDGPU, Nouveau y USB Audio comprobados como módulos | Verificar pantalla, aceleración, audio y retorno de imagen después de suspensión | Pendiente físico |
| Suspensión y recuperación | S3 con QEMU/Q35 como caso virtual, y recuperación Debian por GRUB | Ejecutar ciclos de suspensión/reanudación en equipos con S3 y s2idle; comprobar almacenamiento, red y vídeo tras cada ciclo | Pendiente físico |
| Seguridad y UEFI | UEFI OVMF, UKI de confianza y rechazo de UKI ajena. Política BPF y memoria comprobadas en CI | Verificar claves de arranque, lockdown, firma de módulos y mitigaciones del procesador. La base carece de firma de módulos y lockdown | Pendiente físico |

Para cada equipo, registrar modelo, revisión UEFI, CPU, dispositivos PCI/USB, versión de firmware, paquete exacto y resultado por fila. `scripts/amd64-inventory` emite un inventario de solo lectura y muestra el estado de Secure Boot si `mokutil` está disponible. Si `lsusb` falla, consulta los IDs de fabricante y producto en sysfs. Registra el modo de lockdown y el valor de `sig_enforce` cuando el kernel los expone. Antes de compartirlo, revisar los mensajes de firmware recogidos del kernel. Registrar además el controlador asociado, los fallos observados y los pasos de recuperación bajo el kernel de la distribución.

Los estados del paquete Alpha 3 proceden de su auditoría y matriz virtual. La disponibilidad de un controlador en el paquete mantiene pendiente la operación del dispositivo real. [CI de Alpha 3](https://github.com/Dirix24/Kernel-NC/actions/runs/47307836218)

## Pruebas virtuales de resistencia

| Perfil | CPU | RAM | Almacenamiento y red |
| --- | --- | --- | --- |
| `compact` | 1 | 512 MiB | PC con VirtIO legado |
| `modern` | 2 | 1024 MiB | Q35 con VirtIO moderno y ciclo ACPI S3 |
| `multicore` | 4 | 2048 MiB | Q35 con NVMe y red VirtIO moderna |

El ensayo ejecuta cuatro cargas simultáneas durante 60 a 14 400 segundos. Cada iteración tiene hasta 90 segundos y cada carga emite progreso por consola. El supervisor del anfitrión corta QEMU ante avisos del kernel, bloqueos RCU o errores de E/S. También limita a 180 segundos el arranque hasta el comienzo de la carga y los intervalos sin avance de cada carga activa. Tras la carga se vuelven a cargar los módulos de disco y red, se verifica el contenido persistido, se recupera conectividad y se comprueba ext4 con `e2fsck -fn` en la imagen de prueba desmontada.

El trabajo `endurance` usa el mismo paquete de CI durante 7200 segundos en el perfil `multicore`. Después de la integración, el flujo también permite solicitarlo mediante la opción manual `endurance`. Las evidencias son el registro de consola y sus contadores por carga. Los ensayos de varias horas en hardware físico siguen pendientes.

## Reproducibilidad del paquete

Dos compilaciones de Alpha 2 produjeron el mismo `bzImage` y la misma configuración efectiva. El comparador de archivos del paquete encontró una única diferencia de contenido en `changelog.Debian.gz`, que también cambió el manifiesto `md5sums`. El generador de Linux 6.12.120 estampaba la hora de pared al producir el changelog. El parche de empaquetado usa `SOURCE_DATE_EPOCH` y la compilación comprueba el valor con `dpkg-parsechangelog`. La firma y el SHA-256 del código upstream se comprueban antes de aplicar el parche.

Los perfiles `sata` (3 vCPU y 3072 MiB) y `usb` (2 vCPU y 768 MiB) comprueban respectivamente AHCI y USB Storage con un disco desechable y Ethernet `e1000e`. La prueba verifica el controlador y el bus en sysfs, el número de CPU y la memoria disponible. Comprueba pérdida cero de ICMP y verifica por contenido cada transferencia TFTP de 64 KiB desde el servidor interno de QEMU. Al terminar comprueba ext4 y vuelve a activar la interfaz. Estos perfiles ejercitan controladores integrados. Los perfiles VirtIO y NVMe conservan la prueba de descarga y recarga de módulos.

En Alpha 3, la auditoría de dos artefactos encontró que la imagen Debian y el paquete de cabeceras de espacio de usuario coincidían byte a byte comparando el PR #11 con el commit integrado. El paquete de cabeceras del kernel tenía diferencias en `tools/objtool/objtool` y `DEBIAN/md5sums`. Las secciones de código y datos de solo lectura de objtool coincidían. Su información DWARF contenía el nombre aleatorio del directorio de compilación y también cambiaba el identificador ELF de build. Para Alpha 3.1 se remapea ese prefijo en la compilación de las herramientas anfitrionas. El trabajo `reproducible-host-tools` compara dos compilaciones completas del mismo commit.
