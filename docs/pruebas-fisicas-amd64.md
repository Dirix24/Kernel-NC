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

## Preparación de la sesión física

1. Reservar un equipo Intel y otro AMD dedicados a pruebas. Guardar una copia de seguridad y preparar un medio Debian de recuperación ya verificado. Confirmar que el kernel Debian anterior arranca desde su entrada y registrar su versión antes de probar Kernel-NC.
2. Desde Debian, obtener el inventario de solo lectura y auditar el paquete sin instalarlo. Anotar solo identificadores de hardware pertinentes y retirar números de serie y direcciones de red de los registros compartidos.
3. Probar primero el candidato desde un medio externo dedicado. Conservar UEFI Secure Boot y su configuración actual. Si la clave del candidato no pertenece al conjunto de confianza del laboratorio, seguir con los ensayos virtuales y marcar el ensayo físico como bloqueado hasta disponer de una cadena autorizada.
4. Si el operador decide probar una instalación en el equipo dedicado, confirmar el hash y que el paquete usa una identidad diferente de Debian. Arrancar de forma manual, usar solo volúmenes reservados para pruebas de escritura y volver al kernel Debian desde el menú antes de retirar el paquete experimental.
5. Conservar manifiesto, configuración, registros de arranque y suspensión y las versiones de firmware con la [matriz de compatibilidad](compatibilidad-amd64.md). Si falla el arranque, seleccionar Debian desde el menú o usar el medio de recuperación, y recoger las evidencias disponibles antes de reintentar.

## Informe por equipo

Ejecuta `scripts/amd64-lab-report EQUIPO PAQUETE_DEB DIRECTORIO_NUEVO` con un identificador de laboratorio que no incluya nombres personales. Conserva los tres archivos y repite la captura en otro directorio al arrancar la RC y al volver a Debian. El preflight comprueba la huella del paquete y la plataforma visible. El inventario recoge firmware, controladores, modo de arranque, temperaturas y estado de interfaces cuando esos datos son accesibles.

Para registrar resultados observados, proporciona como cuarto argumento un TSV sin cabecera con tres campos por línea: identificador de comprobación, `APROBADO` o `FALLO`, y referencia al registro observado. Usa los identificadores de `resultados.tsv`. Los escenarios omitidos permanecen como `NO PROBADO`. El script no acciona suspensión, red, discos ni firmware. El operador registra el arranque, las transiciones y la recuperación con la [guía RC](release-candidate-amd64.md).
