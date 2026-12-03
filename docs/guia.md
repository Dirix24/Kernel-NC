# Compilación e instalación

En Debian o Ubuntu AMD64, instala las dependencias:

```sh
sudo apt-get install build-essential patch bc bison flex rsync kmod libssl-dev libelf-dev dwarves debhelper fakeroot cpio qemu-system-x86 busybox-static e2fsprogs curl gnupg xz-utils
scripts/build verify
scripts/build deb
```

El script fija la revisión de Linux desde `upstream/version`, comprueba la firma contra la huella oficial de Greg Kroah-Hartman y guarda el hash del tarball. Usa WKD para obtener la clave. Para usar una copia local de la clave pública, indica su ruta con `KERNEL_SIGNING_KEY`. Cada ejecución tiene un directorio propio bajo `build/`.

Para generar solo la imagen y compilar los módulos, usa `scripts/build image`. El script fija la identidad, fecha y número de compilación. Para comparar artefactos entre ejecuciones, utiliza la misma cadena de herramientas y comprueba los hashes. La reproducibilidad bit a bit está pendiente de validación.

## Validación de arranque

En el directorio que el script indica al terminar, comprueba los hashes y ejecuta la prueba con las rutas correspondientes:

```sh
(cd RUTA_DE_COMPILACION && sha256sum -c SHA256SUMS)
scripts/smoke RUTA_DE_COMPILACION/bzImage "$(command -v busybox)"
```

El initramfs inicia BusyBox, monta devtmpfs, procfs y sysfs, consulta CPU y memoria, verifica el sufijo del kernel y apaga la máquina virtual. El registro queda junto a la imagen. Si añades el paquete `linux-image-*.deb` como tercer argumento, la prueba compara la imagen con la empaquetada y carga sus módulos VirtIO. También escribe y lee un archivo ext4 en un disco virtual y comprueba la conexión con la puerta de enlace de QEMU. El modo de dos argumentos conserva la prueba básica. Consulta los [criterios pendientes](pendientes.md) para el resto de la validación.

## Instalación y recuperación en una máquina de pruebas

Después de validar el arranque, conserva el kernel de la distribución y toma una instantánea de la máquina virtual. Instala el paquete de imagen concreto con `sudo apt install ./linux-image-VERSION_amd64.deb`, sustituyendo el nombre por el archivo generado. Reinicia y comprueba `uname -r`.

Para recuperar el sistema, elige el kernel de la distribución desde las opciones avanzadas de GRUB o restaura la instantánea. Una vez iniciado con el kernel anterior, consulta el nombre exacto de kernel-NC con `dpkg-deb -f ARCHIVO.deb Package` y elimínalo con `sudo apt remove NOMBRE_DEL_PAQUETE`.

## Mantenimiento

Al actualizar Linux 6.12 LTS, revisa el changelog upstream, fija la nueva revisión y repite la verificación, compilación y prueba de arranque antes de distribuir paquetes.

- [Linux Kernel Archives](https://www.kernel.org/)
- [Firmas y huellas oficiales](https://www.kernel.org/signature.html)
