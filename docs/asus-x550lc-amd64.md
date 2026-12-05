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


## Audio físico informado y control reproducible

El operador informó que RC2 llega al escritorio del ASUS X550LC y deja PipeWire con Dummy Output. La consola indica `Cannot probe codecs, giving up` para los controladores 00:03.0 y 00:1b.0. El registro facilitado carece del hash de la ISO, por lo que conservar esta observación como evidencia de la sesión física requiere registrar la identidad del medio en la siguiente prueba.

La comparación de solo lectura con Debian 6.12.118+deb13-amd64 identificó HDMI Intel Haswell `8086:2807` y Realtek ALC3236 `10ec:0233`, subsistema analógico `1043:11af`. Se observaron PCM HDMI de salida y ALC3236 con reproducción y captura. Debian tiene `CONFIG_SND_HDA_INTEL=m` y `CONFIG_SND_HDA=m`; RC2 tiene ambas opciones en `y` y empaqueta los códecs HDMI, Realtek y genérico como módulos firmados.

Un control QEMU con el binario RC2 publicado, Intel HDA ICH9 y un códec dúplex reprodujo el aviso de sondeo. Cargar el códec genérico después logró identificar sus pines, pero `/proc/asound/cards` siguió vacío tras diez segundos. En Linux 6.12.120, `sound/pci/hda/hda_bind.c` guarda la solicitud automática del módulo de códec bajo `#ifdef MODULE`. Si la configuración del códec falla, `hda_intel.c` abandona la inicialización antes de `snd_card_register()`. El candidato RC3 prueba el audio por la ruta modular y exige PCM de reproducción y captura en el perfil moderno de QEMU. [PR #45](https://github.com/Dirix24/Kernel-NC/pull/45).

La salida analógica, auriculares, captura, HDMI, silencio y recuperación tras suspensión requieren pruebas físicas. Recoge antes `aplay -l`, `/proc/asound/cards`, `/proc/asound/pcm`, el códec asociado y los permisos de `/dev/snd`. Compara con Debian antes de evaluar perfiles UCM, udev, WirePlumber o parámetros del modelo.

## Periféricos y ACPI

- Wi-Fi `1814:3290` se resuelve a `rt2800pci` en el paquete RC2, con `CONFIG_RT2800PCI_RT3290=y`. La raíz de MAJIX contiene `rt3290.bin`. Pendientes asociación, DHCP, DNS, transferencia, reconexión y suspensión con el candidato.
- Bluetooth PCI `1814:3298` no se asocia a ningún módulo del paquete RC2 al resolver el modalias completo. Debian también muestra la función sin controlador. BlueZ y el soporte Bluetooth USB no cubren esa función PCI. [Incidencia Debian](https://bugs.debian.org/cgi-bin/bugreport.cgi?bug=820570).
- El lector Realtek conserva `CONFIG_MISC_RTSX_PCI=m` y `CONFIG_MMC_REALTEK_PCI=m`. Pendientes una tarjeta de prueba, escritura autorizada, extracción y reconexión.
- El error AML en `HS15._PLD` requiere comparar mensajes de Debian y Kernel-NC con idéntico BIOS y periféricos. La tabla DSDT y el registro completo del kernel no eran legibles en la sesión de diagnóstico. El acceso a las opciones `s2idle` y `deep` en Debian no acredita la reanudación. Conserva ACPI y USB activos.
