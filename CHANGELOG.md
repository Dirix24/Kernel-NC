# Historial de cambios

## 0.1.0 Alpha 2 — en validación

- Ensayo AMD64 de dos horas, matriz QEMU y diagnóstico de bloqueos por carga.
- Controlador NVMe como módulo y ciclo de suspensión y reanudación ACPI S3 en Q35.
- Inventario de solo lectura y matriz de validación de hardware físico.
- Fecha reproducible del changelog del paquete Debian, comprobada durante el empaquetado.

## 0.1.0 Alpha — en preparación

### Seguridad

- Fragmento de autoprotección AMD64 y comprobación de la configuración efectiva después de Kconfig.

### Base inicial

- Base Linux 6.12.120 LTS con verificación de firma OpenPGP.
- Prueba de arranque UEFI desde una ISO temporal con ISO 9660, SquashFS y OverlayFS.
- Perfil AMD64 Universal con sufijo de kernel `-kernel-nc-alpha`.
- Flujo para construir paquetes Debian, generar sumas SHA-256 y probar el arranque en QEMU.
- Comprobación en CI de SHA-256, arquitectura y coincidencia de la imagen con el paquete Debian.
- Prueba en QEMU de carga de módulos VirtIO, escritura y lectura en ext4 y conectividad con la puerta de enlace virtual.

## Validación Universal de diciembre de 2026

- Perfiles de arranque x86 de 32 bits y ARM32 integrados.
- Pruebas ext4, VirtIO TCP y carga de veth para ARM64 y RISC-V.
- Selección de paquete Debian por ABI nativa y verificación del manifiesto.
- Verificación de RC2 a partir del artefacto AMD64 que completó dos horas de resistencia.

- Se añadieron comprobaciones de afinidad y cálculo en dos vCPU para las seis imágenes experimentales, usando sus artefactos existentes.
- Se documentaron la causa del fallo HDA reproducido en RC2 y la comparación física con Debian.

## Actualización / Update

Se organizaron las portadas bilingües de las ramas permanentes y se documentó su sincronización. RC3 conserva su condición experimental y la evidencia del bloqueo RCU.

Added bilingual landing pages for permanent branches and documented synchronization. RC3 retains its experimental status and RCU incident evidence.

- Precisado el alcance de Kernel-NC como componente independiente del sistema y del escritorio. / Clarified the scope of Kernel-NC as a distribution-independent kernel component.
