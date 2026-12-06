# Informes de seguridad

Usa el canal privado de informes de vulnerabilidades de [GitHub](https://github.com/Dirix24/Kernel-NC/security) si está habilitado. Si falta, solicita un canal privado al mantenedor sin publicar datos técnicos sensibles. Incluye versión, commit, SHA-256, perfil y alcance. Mantén fuera de los informes públicos las claves, contraseñas y datos personales.

Las imágenes antiguas se preservan como evidencia y quedan sujetas a su estado de publicación. Antes de distribuir una imagen, verifica el manifiesto y revisa la cadena de firma EFI y de módulos. Usa claves efímeras en CI y reserva la cadena de distribución para el operador.

## Identidad de binarios

Comprueba el SHA-256 del paquete y la procedencia CI antes de validar una versión. El alcance de Secure Boot y firma de módulos se documenta por plataforma. Las claves efímeras del laboratorio solo se autorizan en el firmware virtual correspondiente.

El [candidato de actualización LTS](https://www.kernel.org/pub/linux/kernel/v6.x/stable-review/) se revisa antes de adoptar una versión publicada. La base sigue siendo Linux 6.12.120; la revisión de 6.12.121 incluye cambios en HDA, ACPI, OverlayFS y RCU, cuya presencia no acredita que resuelvan los avisos locales.

## Actualización / Update

Verifica el manifiesto del artefacto y su procedencia. Usa claves de laboratorio en CI y una cadena autorizada en equipos reales. Mantén la recuperación Debian disponible.

Verify the artifact manifest and provenance. Use laboratory keys in CI and an authorized boot chain on physical hardware. Keep Debian recovery available.

For confidential reports, use GitHub’s private vulnerability reporting if available or request a private channel from the maintainer. Provide version, commit, package hash and affected profile. Keep private keys, credentials and personal information out of public issues, workflow logs and artifacts.
