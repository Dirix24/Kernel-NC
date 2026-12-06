# Compilación y arranque / Build and boot

## Español

Usa Debian 13 con `gcc-loongarch64-linux-gnu`, `libc6-dev-loong64-cross`, Git, build-essential, bc, bison, flex, libssl-dev, libelf-dev, dwarves, kmod, curl, gnupg y xz-utils. Consulta [.github/workflows/powerpc-loongarch.yml](../.github/workflows/powerpc-loongarch.yml) para ver la lista de paquetes de QEMU y firmware del entorno de referencia.

```sh
scripts/build-cross loongarch64 build/loongarch64
(cd build/loongarch64 && sha256sum --strict -c SHA256SUMS)
```

El directorio de salida debe ser nuevo. El script descarga Linux upstream y comprueba su firma y su SHA-256 antes de compilar. Para verificar solo la fuente ejecuta `scripts/build verify`. `KERNEL_SIGNING_KEY` permite indicar una copia local de la clave pública upstream cuya huella fija el script.

La salida contiene `Image` (vmlinuz.efi), `modules.tar.xz`, `kernelrelease` y el manifiesto. Para preparar una VM o una raíz de pruebas, usa el kernel y su initramfs en la cadena de arranque de destino y extrae los módulos en la raíz correspondiente. Conserva la entrada de arranque anterior. El perfil de referencia usa `qemu-system-loongarch64` con la464 y firmware qemu-efi-loongarch64. El workflow de compilación muestra el comando y los parámetros exactos. El workflow de ejecución sobre artefactos históricos verifica el manifiesto fijado en su matriz y su ejecución no da evidencia de un binario posterior.

## English

Use Debian 13 with `gcc-loongarch64-linux-gnu`, `libc6-dev-loong64-cross`, Git, build-essential, bc, bison, flex, libssl-dev, libelf-dev, dwarves, kmod, curl, gnupg and xz-utils. The [build workflow](../.github/workflows/powerpc-loongarch.yml) lists the required QEMU and firmware packages. Run the commands above with a new output directory. The script verifies upstream Linux's signature and SHA-256 before building. Run `scripts/build verify` for source verification alone. `KERNEL_SIGNING_KEY` can point to a local copy of the upstream public key whose fingerprint the script pins.

The output includes `Image` (vmlinuz.efi), `modules.tar.xz`, `kernelrelease` and the manifest. For a test VM or root filesystem, use the matching kernel and initramfs in the target boot chain and extract its modules into the intended test root. Keep the prior boot entry. The reference profile uses `qemu-system-loongarch64` with la464 and qemu-efi-loongarch64 firmware. The workflow shows the full boot command. The historical runtime workflow checks its pinned manifest and applies to that artifact only.
