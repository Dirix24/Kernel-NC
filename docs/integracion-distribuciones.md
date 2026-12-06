# Integración de Kernel-NC en distribuciones

El ensamblador Live debe consumir un conjunto de artefactos de una sola compilación. Registra el commit de Kernel-NC, la versión y huella del Linux upstream, la configuración efectiva, el release obtenido de kernelrelease, la arquitectura del ABI, el manifiesto SHA-256 y la referencia a las pruebas. Comprueba el manifiesto obtenido por un canal de confianza antes de extraer archivos.

En Debian, `scripts/architecture --select-deb DIRECTORIO` devuelve el único paquete de imagen para el ABI nativo cuyo contenido aparece en el manifiesto. Rechaza paquetes incompatibles, alterados o ambiguos. Para la RC2 publicada, comprueba los adjuntos con `sha256sum --strict -c SHA256SUMS.download` y usa `scripts/architecture --select-deb DIRECTORIO SHA256SUMS.download` para seleccionar la imagen. `--check-deb PAQUETE` conserva la comprobación de ABI para un archivo seleccionado. Los artefactos cruzados Image y modules.tar.xz se consumen directamente con el firmware adecuado. No deben presentarse como paquetes Debian.

## Contrato de arranque y recuperación

1. Empareja la imagen de kernel con los módulos de exactamente el mismo release. Prepara las dependencias con depmod en la raíz preparada y conserva las firmas. Empaqueta el firmware autorizado con sus avisos de licencia.
2. Genera initramfs para almacenamiento y filesystem de arranque. Comprueba que reconoce ISO 9660, el códec y los xattrs de SquashFS y la capa OverlayFS. Conserva los archivos EFI y la entrada del kernel original. Mantén el kernel e initramfs de recuperación con nombres separados.
3. En Secure Boot, utiliza una cadena EFI autorizada por el operador. Las claves efímeras de CI sirven para pruebas virtuales. Conserva fuentes y manifiestos y protege las claves privadas. Consulta [seguridad de distribución](https://github.com/Dirix24/Kernel-NC/blob/main/docs/release-candidate-amd64.md).
4. Prueba en VM la ruta principal y la recuperación antes de probar en hardware. Registra arranque, almacenamiento, red y dispositivos con la identidad del artefacto. La selección en un medio multiarquitectura corresponde al firmware y al cargador de cada plataforma.

El kernel y udev resuelven modalias, carga modular y eventos hotplug. La distribución decide qué firmware distribuir y cómo configurar los dispositivos. Para MAJIX OS, los futuros perfiles Desktop, Lite y Core y la elección o el cambio de escritorio son tareas de espacio de usuario. Para Ruist OS puede reutilizarse este contrato sin cambiar su repositorio. Usa una copia desechable del medio y una entrada de recuperación antes de intentar una integración.
