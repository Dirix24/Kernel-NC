# Validación AMD64 en equipos Intel y AMD

## Inventario desde el sistema en uso

Ejecutar `scripts/amd64-inventory` y `scripts/amd64-driver-audit /ruta/linux-image-….deb`. El primero consulta el sistema en uso. El segundo extrae el paquete a un directorio temporal para leer su configuración y sus módulos con `modinfo`. Los comandos no requieren cargar drivers, cambiar UEFI, modificar discos ni instalar el paquete. Un firmante declarado en un módulo no confirma que la plataforma confíe en su clave.

Registrar modelo y revisión UEFI, CPU, dispositivos PCI/USB, estado de Secure Boot, SHA-256 del paquete y resultado por fila de la [matriz](compatibilidad-amd64.md). El catálogo de firmware de un driver puede cubrir dispositivos distintos del instalado. Contrastarlo con el PCI/USB ID y los mensajes observados al iniciar el equipo de prueba.

## Ensayo en un equipo dedicado

| Escenario | Evidencia a recoger |
| --- | --- |
| Arranque y recuperación | Conservar el kernel Debian y su entrada de GRUB. Verificar el hash del paquete antes de instalarlo manualmente. Registrar `uname -r` del candidato y del kernel de recuperación. |
| SATA, NVMe y USB | Usar un sistema de archivos de pruebas con espacio reservado. Comparar hashes de archivos después de escribir, sincronizar y releer. Registrar errores de E/S y el dispositivo exacto. |
| Ethernet y Wi-Fi | Registrar controlador, firmware, enlace, pérdida y transferencia con un servidor autorizado en la misma red. Verificar reconexión después de suspensión. |
| Gráficos, audio y Bluetooth | Registrar modo de pantalla, aceleración, sonido y conexión Bluetooth. Verificar cada función tras la reanudación. |
| CPU, RAM y suspensión | Registrar CPU y RAM detectadas, temperatura y avisos RCU/MCE/EDAC bajo carga. Probar S3 o s2idle según el equipo y registrar qué estado se usó. |
| Secure Boot | Mantener la política del equipo. Verificar la cadena de arranque y firma de módulos en un entorno con claves de prueba gestionadas por el operador. Los paquetes Alpha actuales carecen de evidencia de esta validación. |

Detener el ensayo ante corrupción, pérdida persistente de enlace, calentamiento fuera de los límites del equipo o fallos de arranque. Utilizar la entrada del kernel anterior para recuperar el equipo y preservar los registros. Las pruebas virtuales sirven como referencia. Las filas físicas siguen pendientes.

## Avisos RCU

Una ejecución local con QEMU TCG y 4 vCPU registró `rcu_preempt detected stalls` antes de iniciar el espacio de usuario. También informó que un temporizador no había despertado la tarea RCU. La ejecución coincidió con otra VM de carga en el mismo anfitrión. La contención es una hipótesis. El registro no permite identificar la causa de forma concluyente.

El [ensayo NVMe de dos horas en CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47166042903/job/144476037679) completó el perfil de 4 vCPU y 2048 MiB con la detección RCU activa. Para reproducir la incidencia, conservar tanto la salida serial como la versión de QEMU, perfil, carga del anfitrión y configuración del kernel. Repetir primero con una sola VM y después con carga controlada en el anfitrión.
