# Kernel-NC x86

x86 de 32 bits. La CPU mínima y la política PAE del perfil distribuible siguen pendientes.

[Arquitecturas y estados](../../docs/arquitecturas.md) · [Contribuir](../../CONTRIBUTING.md)

El primer perfil x86 usa i386_defconfig, una CPU virtual i686 con ACPI y QEMU pc. Usa `scripts/build-cross x86 DIRECTORIO_NUEVO` con `i686-linux-gnu-gcc`. El archivo Image de salida contiene un bzImage para BIOS. El soporte de estaciones físicas y la CPU mínima de distribución requieren pruebas propias.

## Verificación

Se aprobaron dos vCPU, memoria, ext4, eco TCP VirtIO y `nf_log_syslog` sobre la imagen i686 ya compilada.

[Matriz, artefactos y SHA-256](../../docs/evidencias-universal.md).
