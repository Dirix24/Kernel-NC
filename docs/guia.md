# Compilación y arranque / Build and boot

## Español

Usa Debian 13 con `gcc-powerpc64le-linux-gnu`, `libc6-dev-ppc64el-cross`, Git, build-essential, bc, bison, flex, libssl-dev, libelf-dev, dwarves, kmod, curl, gnupg y xz-utils. Consulta [.github/workflows/powerpc-loongarch.yml](../.github/workflows/powerpc-loongarch.yml) para ver la lista de paquetes de QEMU y firmware del entorno de referencia.

```sh
scripts/build-cross powerpc build/powerpc
(cd build/powerpc && sha256sum --strict -c SHA256SUMS)
```

El directorio de salida debe ser nuevo. El script descarga Linux upstream y comprueba su firma y su SHA-256 antes de compilar. Para verificar solo la fuente ejecuta `scripts/build verify`. `KERNEL_SIGNING_KEY` permite indicar una copia local de la clave pública upstream cuya huella fija el script.

La salida contiene `Image` (vmlinux ELF), `modules.tar.xz`, `kernelrelease` y el manifiesto. Para preparar una VM o una raíz de pruebas, usa el kernel y su initramfs en la cadena de arranque de destino y extrae los módulos en la raíz correspondiente. Conserva la entrada de arranque anterior. El perfil de referencia usa `qemu-system-ppc64` con Open Firmware y consola hvc0. El workflow de compilación muestra el comando y los parámetros exactos. El workflow de ejecución sobre artefactos históricos verifica el manifiesto fijado en su matriz y su ejecución no da evidencia de un binario posterior.

## English

Use Debian 13 with `gcc-powerpc64le-linux-gnu`, `libc6-dev-ppc64el-cross`, Git, build-essential, bc, bison, flex, libssl-dev, libelf-dev, dwarves, kmod, curl, gnupg and xz-utils. The [build workflow](../.github/workflows/powerpc-loongarch.yml) lists the required QEMU and firmware packages. Run the commands above with a new output directory. The script verifies upstream Linux's signature and SHA-256 before building. Run `scripts/build verify` for source verification alone. `KERNEL_SIGNING_KEY` can point to a local copy of the upstream public key whose fingerprint the script pins.

The output includes `Image` (vmlinux ELF), `modules.tar.xz`, `kernelrelease` and the manifest. For a test VM or root filesystem, use the matching kernel and initramfs in the target boot chain and extract its modules into the intended test root. Keep the prior boot entry. The reference profile uses `qemu-system-ppc64` with Open Firmware and hvc0 console. The workflow shows the full boot command. The historical runtime workflow checks its pinned manifest and applies to that artifact only.
