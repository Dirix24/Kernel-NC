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

Para registrar resultados observados, proporciona como cuarto argumento un TSV sin cabecera con tres campos por línea: identificador de comprobación, `APROBADO` o `FALLO`, y ruta relativa al registro observado. Usa los identificadores de `resultados.tsv`. Los escenarios omitidos permanecen como `NO PROBADO`. El script no acciona suspensión, red, discos ni firmware. El operador registra el arranque, las transiciones y la recuperación con la [guía RC](release-candidate-amd64.md).

## Arranque de RC1 desde un medio externo

Realizar primero una copia de seguridad, verificar el medio Debian de recuperación y arrancar la entrada Debian existente con Secure Boot activo. Registrar ese arranque antes de continuar. Hace falta un medio externo dedicado y un certificado EFI del laboratorio que pertenezca a la cadena de arranque autorizada del equipo. Si falta alguno de esos requisitos, mantener las filas físicas como `NO PROBADO`.

1. Obtener la [RC1 publicada](https://github.com/Dirix24/Kernel-NC/releases/tag/v0.1.0-rc1-amd64), verificar el ZIP y su manifiesto interior, y contrastar el hash de `linux-image` con la [guía RC](release-candidate-amd64.md). El kernel de la UKI debe ser el `bzImage` de ese ZIP.
2. En un entorno de preparación aislado, generar el initramfs para ese release con los módulos firmados del paquete. Configurar la raíz del sistema de pruebas en el medio externo y verificar que su configuración de montaje solo apunta a volúmenes externos. Aplicar la [guía de UKI y firma](release-candidate-amd64.md#uefi-con-secure-boot). Comprobar la firma y ensayar el mismo medio en OVMF antes de ir al laboratorio.
3. En el medio externo ya preparado, colocar la UKI en `EFI/BOOT/BOOTX64.EFI` de su partición EFI. El operador selecciona el medio desde el menú de arranque temporal del firmware. No hace falta cambiar el orden de arranque persistente, ni inscribir claves durante el ensayo. Comprobar `uname -r`, Secure Boot, Lockdown y firma obligatoria antes de probar dispositivos.
4. Capturar evidencias separadas para NVMe, SATA y USB. Registrar controlador, ID del dispositivo y firmware cuando corresponda. Usar almacenamiento externo de laboratorio para las escrituras. Para Ethernet y Wi-Fi registrar enlace, transferencia y reconexión. Para gráficos, sonido y Bluetooth registrar la operación observada. Guardar temperaturas antes, durante y después de la carga. Registrar el modo S3 o s2idle utilizado y repetir las operaciones críticas al reanudar.
5. Arrancar Debian desde su entrada anterior con la política Secure Boot del equipo intacta. Registrar la versión del kernel, el acceso a almacenamiento y red y cualquier error. Si Debian falla, usar el medio de recuperación y anotar `FALLO`. Si el paso no se ejecutó, anotar `NO PROBADO`.

En el TSV de resultados, la tercera columna identifica un archivo local regular y no vacío dentro del directorio del TSV. Se permiten subdirectorios. El validador rechaza componentes relativos especiales, enlaces simbólicos y caracteres de control. El informe conserva solo la huella SHA-256. El informe actualizado usa Python 3.11 o posterior y debe ejecutarse desde el repositorio, con `scripts/hash-lab-evidence` junto a los otros scripts. Su inventario reduce datos identificables, usa índices de interfaz y omite mensajes crudos de firmware. Antes de compartirlo, el operador revisa identificadores y separa los registros originales. El preflight, la presencia en sysfs y la carga de un módulo no califican automáticamente ninguna prueba funcional.
