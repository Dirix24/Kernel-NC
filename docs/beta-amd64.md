# Criterios para Kernel-NC Beta AMD64

La decisión de publicar una Beta se toma sobre un commit y un paquete identificados por su SHA-256. El objetivo del 15 de diciembre de 2026 no sustituye los criterios de aceptación.

| Área | Evidencia necesaria para la Beta |
| --- | --- |
| Fuente y paquete | Firma PGP upstream, configuración efectiva conservada y manifiesto SHA-256 verificado. Repetir la compilación con la misma cadena y comparar la imagen y el paquete. |
| Controladores | Conservar el inventario de integrados, módulos y dependencias del paquete. En equipos Intel y AMD, registrar por dispositivo el ID, el módulo cargado, el firmware suministrado por la distribución y la operación comprobada. |
| Arranque y recuperación | Aprobar UEFI Live y la recuperación automatizada Debian. Verificar el retorno al kernel Debian desde el menú de arranque con su propia cadena de confianza. |
| Seguridad | Arrancar en OVMF con Secure Boot aplicado y claves de prueba del operador. Comprobar el rechazo de una imagen sin firma válida. Verificar por separado la política de firma de módulos y lockdown en el perfil destinado al arranque seguro. |
| Resistencia | Ejecutar como mínimo dos horas de carga combinada de CPU, memoria, almacenamiento y red con el paquete candidato. Conservar serie, progreso y resultado. Investigar los bloqueos, errores de E/S, fallos de memoria y pérdidas de red antes de publicar. |
| Hardware físico | Ejecutar la [matriz física](pruebas-fisicas-amd64.md) en Intel y AMD. Registrar UEFI, almacenamiento, red, gráficos, sonido y suspensión. Enumerar equipos y familias que queden por validar. |

El aviso RCU observado en QEMU TCG y los reensayos están registrados en la [guía de pruebas físicas](pruebas-fisicas-amd64.md). Conservar los registros y comparar los ensayos de la Beta con ese caso. Una prueba satisfactoria en VM cubre el perfil virtual utilizado.

## Firma EFI con certificado de prueba

Descarga el artefacto `kernel-nc-amd64-universal` de la ejecución que se va a certificar y comprueba su procedencia en GitHub Actions. El manifiesto comprueba la integridad del archivo, por lo que debe proceder de la misma ejecución de confianza. Con `sbsigntool` instalado, proporciona una clave privada y un certificado PEM gestionados por el operador. Conserva la clave fuera del repositorio y de los artefactos.

```bash
scripts/sign-amd64-efi "$artefacto" "$clave_prueba" "$certificado_prueba" "$salida_efi"
sbverify --cert "$certificado_prueba" "$salida_efi"
```

El resultado es un `bzImage` EFI firmado. El ensayo automatizado usa claves efímeras y comprueba firma válida, rechazo con otro certificado, rechazo de la imagen sin firma, detección de alteración en una sección PE y rechazo de un artefacto con SHA-256 incorrecto.

Para completar la validación del arranque firmado, usa un disco y una copia de las variables de OVMF desechables. Inscribe las claves de prueba exclusivamente en la VM. Prepara una ruta EFI que entregue el kernel, initramfs y línea de comandos. Ejecuta un caso de arranque y otro de rechazo con el mismo conjunto de variables y conserva el registro serie y el estado de Secure Boot. La firma de la imagen se verifica en CI. La aplicación de la política por el firmware y la integridad de la ruta completa de arranque requieren ese ensayo adicional.

La política de firma de módulos y el mecanismo de lockdown requieren configuración y pruebas propias. La [documentación upstream de firma de módulos](https://docs.kernel.org/6.12/admin-guide/module-signing.html) detalla las opciones y gestión de certificados. Cualquier cambio de esa política debe comprobar también las cargas de módulos necesarias para arrancar y recuperar el sistema.
