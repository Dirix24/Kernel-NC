# Primer arranque físico de MAJIX OS en ASUS X550LC

Registro del operador del 5 de diciembre de 2026. ASUS X550LC, Core i7-4500U, gráficos Intel Haswell y GeForce GT 720M, 9,17 GiB reconocidos, Plasma 6.3.6 y Kernel-NC `6.12.120-secure-kernel-nc-alpha`. El operador confirmó el arranque Live, el escritorio y OverlayFS. La comparación con Debian y la repetición física con el candidato siguen pendientes.

| Observación | Cambio o siguiente comprobación |
|---|---|
| SquashFS ignoraba xattrs | `CONFIG_SQUASHFS_XATTR=y`. Verificar las capacidades originales de archivos y OverlayFS en la nueva ISO. |
| HDA 00:03.0 y 00:1b.0 no detectaban códecs | Se incorporan los códecs HDMI/DP y Realtek como módulos firmados. Comparar identificadores de códec, salida analógica y HDMI. La presencia de módulos por sí sola no acredita la detección física. |
| Wi-Fi RT3290 sin controlador | `rt2800pci` y variante RT3290 habilitados. El controlador solicita `rt3290.bin`, disponible en el paquete Debian `firmware-mediatek` (non-free-firmware). Confirmar la presencia del firmware, asociación y transferencia. |
| Bluetooth RT3290 sin controlador | Obtener modalias PCI/USB y compararlo con la salida de Debian. El controlador Wi-Fi y su firmware no aportan soporte Bluetooth. |
| Lector RTL8411B sin controlador | Habilitados `rtsx_pci` y `rtsx_pci_sdmmc`. Probar inserción y lectura de una tarjeta de laboratorio. |
| ACPI `AE_AML_BUFFER_LIMIT` en `_SB.PCI0.XHC.RHUB.HS15._PLD` | Capturar BIOS, kernel, mensaje y contexto con ambos kernels en la misma máquina. Sigue sin atribución confirmada. |
| `mokutil` ausente | Dependencia del espacio de usuario. Incluir el paquete Debian en la siguiente ISO cuando se integre el candidato. |

Para comparar, arranca primero la entrada Debian original y después Kernel-NC con las mismas opciones UEFI y los mismos periféricos. Guarda los resultados por separado. Utiliza `uname -r`, `lspci -nnk`, `lsusb`, `journalctl -k -b`, `/proc/asound/card*/codec#*` y los enlaces `driver` del dispositivo en sysfs. Registra el modo Secure Boot con `mokutil --sb-state` si está instalado. No adjuntes números de serie, MAC ni nombres de red. Comprueba temperaturas, ventilación, suspensión y reanudación, qué GPU renderiza y a qué GPU está conectada la salida externa. Conservar ACPI y los detectores durante ambos arranques.

El candidato utiliza `-rc2-secure-kernel-nc-alpha` para coexistir con la versión anterior. Publicar RC2 exige regresión, OVMF, recuperación y resistencia con artefactos identificados por sus hashes.

Fuentes: [Linux 6.12.120](https://www.kernel.org/pub/linux/kernel/v6.x/), [firmware-mediatek en Debian](https://packages.debian.org/trixie/all/firmware-mediatek/filelist) y [licencias de linux-firmware](https://gitlab.com/kernel-firmware/linux-firmware/-/blob/main/WHENCE).
