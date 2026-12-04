# Arranque de una ISO de prueba AMD64

`scripts/smoke-iso BZIMAGE BUSYBOX_ESTATICO OVMF_CODE.fd` genera una ISO temporal que GRUB arranca en QEMU mediante UEFI. El invitado monta la ISO 9660 en solo lectura, lee un sistema SquashFS y comprueba la escritura mediante OverlayFS con una capa superior en RAM.

El trabajo `uefi-live` de **AMD64 Universal** instala las dependencias, descarga la imagen validada por el trabajo de compilación, realiza la prueba y guarda el registro de consola. Consulta sus pasos para reproducirla localmente. El firmware OVMF escogido ejecuta UEFI sin Secure Boot.

Este medio comprueba los mecanismos que necesita una futura ISO live. La integración con un espacio de usuario completo, arranque BIOS, arranque USB en equipos físicos y Secure Boot requiere validación posterior.

## Resultado de referencia

[GitHub Actions 47007372911](https://github.com/Dirix24/Kernel-NC/actions/runs/47007372911) compiló Linux 6.12.120 con el perfil ampliado y concluyó la prueba en QEMU. El registro confirmó `KERNEL_NC_UEFI_OK`, `KERNEL_NC_LIVE_MEDIA_OK` y `KERNEL_NC_OVERLAY_OK`.

## Contrato de integración para Ruist OS y MAJIX OS

Preparar el medio en un entorno de empaquetado aislado con la imagen Debian AMD64 y sus cabeceras desde el mismo manifiesto e identidad de kernel. Antes de crear el initramfs comprobar que coinciden `bzImage`, `/boot/vmlinuz-RELEASE`, la configuración y `/lib/modules/RELEASE`. Incluir los módulos de arranque y sus dependencias, el firmware redistribuible exacto que necesite el hardware objetivo y microcódigo con su procedimiento de distribución. Con firma obligatoria, conservar los módulos empaquetados y comprobar que el initramfs mantiene sus firmas. Los módulos DKMS nuevos requieren una política de firma aprobada.

Para la sesión Live, preparar una raíz SquashFS de solo lectura y una capa superior OverlayFS de RAM o un volumen externo gestionado por el operador. Verificar que la sesión no monte en escritura los discos internos por defecto. Incorporar el arranque UEFI y, para Secure Boot, probar una UKI que cubra el kernel, el initramfs y la línea de comandos. Usar una identidad aceptada por el firmware del laboratorio. El flujo de CI prueba UEFI Live y la UKI bajo Secure Boot en escenarios separados.

Para la ISO instalable, comprobar el particionado y el destino explícito en una VM desechable antes de probar hardware. Mantener el kernel y entrada Debian de recuperación. Exigir evidencias de instalación, primer arranque, actualización, retorno a Debian y retirada de la versión de Kernel-NC. Las distribuciones deben conservar sus propias pruebas de espacio de usuario, selección de firmware, instalación desde USB y arranque físico. [Controladores y firmware](controladores-amd64.md) · [Guía RC y custodia de claves](release-candidate-amd64.md)

El CI [47406134059](https://github.com/Dirix24/Kernel-NC/actions/runs/47406134059) acredita las piezas de UEFI Live sobre un paquete seguro de desarrollo. [CI de RC1](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513) acredita esas pruebas y la recuperación para el binario publicado. Las ISO completas de ambas distribuciones quedan pendientes.
