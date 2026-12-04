# Arranque de una ISO de prueba AMD64

`scripts/smoke-iso BZIMAGE BUSYBOX_ESTATICO OVMF_CODE.fd` genera una ISO temporal que GRUB arranca en QEMU mediante UEFI. El invitado monta la ISO 9660 en solo lectura, lee un sistema SquashFS y comprueba la escritura mediante OverlayFS con una capa superior en RAM.

El trabajo `uefi-live` de **AMD64 Universal** instala las dependencias, descarga la imagen validada por el trabajo de compilación, realiza la prueba y guarda el registro de consola. Consulta sus pasos para reproducirla localmente. El firmware OVMF escogido ejecuta UEFI sin Secure Boot.

Este medio comprueba los mecanismos que necesita una futura ISO live. La integración con un espacio de usuario completo, arranque BIOS, arranque USB en equipos físicos y Secure Boot requiere validación posterior.

## Resultado de referencia

[GitHub Actions 47007372911](https://github.com/Dirix24/Kernel-NC/actions/runs/47007372911) compiló Linux 6.12.120 con el perfil ampliado y concluyó la prueba en QEMU. El registro confirmó `KERNEL_NC_UEFI_OK`, `KERNEL_NC_LIVE_MEDIA_OK` y `KERNEL_NC_OVERLAY_OK`.
