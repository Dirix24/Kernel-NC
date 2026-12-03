# Arranque de una ISO de prueba AMD64

`scripts/smoke-iso BZIMAGE BUSYBOX_ESTATICO OVMF_CODE.fd` genera una ISO temporal que GRUB arranca en QEMU mediante UEFI. El invitado monta la ISO 9660 en solo lectura, lee un sistema SquashFS y comprueba la escritura mediante OverlayFS con una capa superior en RAM.

El flujo **AMD64 UEFI live** instala las dependencias, compila el perfil Universal, realiza la prueba y guarda el registro de consola. Consulta sus pasos para reproducirla localmente. El firmware OVMF escogido ejecuta UEFI sin Secure Boot.

Este medio comprueba los mecanismos que necesita una futura ISO live. La integración con un espacio de usuario completo, arranque BIOS, arranque USB en equipos físicos y Secure Boot requiere validación posterior.
