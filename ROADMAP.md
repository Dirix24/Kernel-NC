# Hoja de ruta

1. **AMD64**. Repetir la prueba física en el ASUS X550LC con la ISO experimental RC2. Comprobar audio analógico y HDMI, Wi-Fi, lector SD, temperaturas, suspensión y recuperación. Comparar ACPI y mantener abierta la incidencia RCU mientras falte su causa. La publicación de RC2 depende de la resistencia del artefacto exacto y de la validación correspondiente.
2. **ARM64 y RISC-V**. Conservar compilación, manifiestos y arranque QEMU como punto de partida. Ampliar cada perfil con E/S de disco, red, paquetes, gestión de firmware y pruebas físicas propias.
3. **x86 y ARM32**. Validar los perfiles BIOS i686 y ARMv7 virt del PR #27. Registrar CPU mínima, ABI, firmware y los dispositivos cubiertos.
4. **PowerPC y LoongArch**. Validar un primer perfil POWER little-endian sobre pSeries y un LoongArch64 sobre QEMU virt. Debian 13 ofrece los compiladores cruzados. Verificar SLOF y el firmware UEFI LoongArch por separado. [pSeries](https://www.qemu.org/docs/master/system/ppc/pseries.html) · [LoongArch virt](https://www.qemu.org/docs/master/system/loongarch/virt.html)
5. **Distribución y seguridad**. Mantener paquetes, fuentes, manifiestos y claves de firma identificables. Verificar cadena EFI, revocación y recuperación física antes de declarar estabilidad.
6. **Integración**. Mantener MAJIX OS como prueba experimental independiente. Documentar la futura integración con Ruist OS y los requisitos de medios con binarios separados por arquitectura.

Consulta los [resultados actuales](docs/arquitecturas.md) y los [criterios de aceptación pendientes](https://github.com/Dirix24/Kernel-NC/blob/main/docs/pendientes.md).

## Próximas validaciones Universal

Ampliar la cobertura de dispositivos de los seis perfiles cruzados y obtener registros físicos. Ya se verificaron el arranque en pSeries y EFI LoongArch64, la memoria, el almacenamiento, la red y la carga de módulos en QEMU. MIPS, MIPS64 y S390x requieren fragmentos Kconfig, compiladores, formato de imagen y plataforma QEMU propios.

La prioridad AMD64 es verificar el candidato HDA con módulo de códec cargado automáticamente, registro de PCM, arranque de MAJIX y resistencia del binario exacto. Completa después la comprobación física de altavoces, micrófonos, HDMI y reanudación.

## Actualización / Update

Antes de reconsiderar RC3, prueba la ISO completa con KVM, un escritorio Plasma visible y audio real. Cada perfil cruzado debe ampliar la validación física por plataforma.

Before reconsidering RC3, validate the full ISO on KVM, a visible Plasma session and physical audio. Expand cross-profile hardware coverage per platform.

Mantener la integración con MAJIX OS y Ruist OS mediante el contrato de paquetes y arranque. La compatibilidad prevista se promueve a verificada al reproducirla sobre un artefacto identificado. / Maintain the package and boot integration contract for downstream distributions. Promote intended compatibility only when an identified artifact has reproduced it.
