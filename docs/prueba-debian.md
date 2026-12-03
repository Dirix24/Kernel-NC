# Prueba de instalación y recuperación en Debian 13

El trabajo `debian-recovery` usa el `.deb` que generó AMD64 Universal. Verifica los hashes de los artefactos y la suma SHA-512 de la [imagen oficial Debian GenericCloud AMD64 del 30 de noviembre de 2026](https://cloud.debian.org/images/cloud/trixie/20261130-2678/).

Para reproducir la prueba con QEMU, OVMF, xorriso y dpkg instalados:

```sh
scripts/smoke-debian debian-13-genericcloud-amd64-20261130-2678.qcow2 LINUX_IMAGE.deb /usr/share/OVMF/OVMF_CODE_4M.fd
```

QEMU abre el disco con una capa temporal y una red virtual aislada. El DHCP interno permite que Debian complete el arranque sin esperar por una interfaz ausente. Cloud-init carga el paquete desde un CD de datos. El invitado instala el paquete, verifica que se generaron el kernel y el initramfs, selecciona el nuevo kernel en GRUB y arranca con él. A continuación, selecciona el kernel anterior, vuelve a arrancar y retira el paquete. El registro serial conserva un marcador por etapa y queda junto al paquete.

En las pruebas sin interfaz de red, Debian consumió buena parte del límite de QEMU esperando a `systemd-networkd-wait-online`. La prueba usa ahora el DHCP interno de QEMU con `restrict=on`, que impide conexiones al anfitrión y al exterior.

Durante la creación del initramfs, Debian detectó dependencias de firmware ausentes para Realtek `r8169` y la base de datos regulatoria Wi-Fi. Las ISO futuras deberán seleccionar los paquetes de firmware para el hardware objetivo y comprobar la carga de la base regulatoria firmada.

La [primera ejecución de CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47010046412) confirmó instalación, arranque y recuperación. El proceso agotó su tiempo durante la regeneración de GRUB al retirar el paquete. El servicio pasa el registro por el journal y la consola de systemd para evitar abrir `ttyS0` directamente. La retirada tiene un límite propio para que un fallo quede visible en el registro. La repetición local en QEMU 10.0.13 terminó con los cuatro marcadores de éxito y el apagado del invitado. La prueba usó el paquete de la [ejecución 47011574264](https://github.com/Dirix24/Kernel-NC/actions/runs/47011574264). La imagen Debian conservó su SHA-512 después de la prueba.
