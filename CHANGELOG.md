# Historial de cambios

## 0.1.0 Alpha — en preparación

### Seguridad

- Fragmento de autoprotección AMD64 y comprobación de la configuración efectiva después de Kconfig.

### Base inicial

- Base Linux 6.12.120 LTS con verificación de firma OpenPGP.
- Perfil AMD64 Universal con sufijo de kernel `-kernel-nc-alpha`.
- Flujo para construir paquetes Debian, generar sumas SHA-256 y probar el arranque en QEMU.
