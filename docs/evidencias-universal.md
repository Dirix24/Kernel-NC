# Evidencias de Kernel-NC Universal

Base común Linux 6.12.120 LTS. Las pruebas siguientes se realizaron en QEMU. Para reproducirlas, consulta los workflows del repositorio y conserva el manifiesto interno junto con la configuración efectiva, la consola serie y el ID de ejecución.

| Plataforma | Compilación y arranque | Memoria | Almacenamiento, red y módulos | Seguridad y paquetes | Validación física |
| --- | --- | --- | --- | --- | --- |
| AMD64 | Debian amd64, UEFI Live y cinco perfiles QEMU | Resistencia de dos horas, CPU y RAM | NVMe, SATA, USB, Ethernet y recuperación Debian aprobados | OVMF Secure Boot, Lockdown y firma obligatoria de módulos, con pruebas negativas | ASUS X550LC previo; candidato exacto y AMD físico pendientes |
| ARM64 | Cruzada y arranque QEMU virt | Prueba verificada de 16 MiB | ext4, eco TCP VirtIO y carga de veth | Archivo experimental con manifiesto; Secure Boot y paquete instalable pendientes | Pendiente |
| RISC-V 64 | Cruzada y arranque QEMU virt | Prueba verificada de 16 MiB | ext4, eco TCP VirtIO y carga de veth | Archivo experimental con manifiesto; Secure Boot y paquete instalable pendientes | Pendiente |
| x86 32 bits | Cruzada y arranque QEMU | Prueba verificada de 16 MiB | ext4, eco TCP VirtIO y carga de nf_log_syslog | Archivo experimental con manifiesto; paquete instalable pendiente | Pendiente |
| ARM32 | Cruzada y arranque QEMU | Prueba verificada de 16 MiB | ext4, eco TCP VirtIO y carga de qrtr | Archivo experimental con manifiesto; paquete instalable pendiente | Pendiente |
| POWER ppc64le | Cruzada y arranque QEMU pSeries | Prueba verificada de 16 MiB | ext4, eco TCP VirtIO y carga de nf_log_syslog | Archivo experimental con manifiesto; Secure Boot y paquete instalable pendientes | Pendiente |
| LoongArch64 | Cruzada y arranque EFI en QEMU virt | Prueba verificada de 16 MiB | ext4, eco TCP VirtIO y carga de veth | Archivo experimental con manifiesto; Secure Boot y paquete instalable pendientes | Pendiente |

## Identidad de artefactos

- AMD64, SHA-256 del paquete de imagen `4d7293c31690bbaf6d6ea4f9c7606a436fb9282afb5d7a7e8a3742322d0d8596`, commit `779f467430852b8fb51833afed5f0e65db372008`. [CI exacto](https://github.com/Dirix24/Kernel-NC/actions/runs/47510799204).
- ARM64, SHA-256 del ZIP `2e2d9fe2ba923a96f0c76a9fc1ab6a0cc255296545184a2bb89555e5691dcb35`. [Compilación y arranque](https://github.com/Dirix24/Kernel-NC/actions/runs/47509141367).
- RISC-V 64, SHA-256 del ZIP `5a16f06fea5e50d46b7dbef11e8cb1a3fb8743b3897ee1a09e58ca57e373d0b0`. La prueba funcional reutiliza ambos binarios. [E/S y módulos](https://github.com/Dirix24/Kernel-NC/actions/runs/47515171692).
- x86, SHA-256 del ZIP `fb846d06a0182baa70334d103a8a8d503d3bfd32d87ac45457b8e5ca3795783c`. [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47512309744).
- ARM32, SHA-256 del ZIP `f63d6e10fbc7a19f93d27085d186ae6b015a8573edd85fb1b679dd3e003d6706`. [CI](https://github.com/Dirix24/Kernel-NC/actions/runs/47512309744).

Continúan abiertas la validación física, la operación de claves de distribución y la investigación del aviso RCU previo. Los ensayos TCG breves de caracterización no establecen su causa. [Caracterización RCU](https://github.com/Dirix24/Kernel-NC/actions/runs/47515361118).

[Manifiestos internos de los artefactos experimentales](manifiestos-universal.md).

La matriz de [pruebas funcionales del PR #39](https://github.com/Dirix24/Kernel-NC/actions/runs/47538815901) reutiliza los cuatro artefactos. En ARM32, QEMU expone los recursos PCI bajo 4 GiB para permitir que el invitado detecte el disco y la red.

- POWER, SHA-256 del ZIP `3c5ae9fe96e9b166e87959637259c9c703c4b8759412e5328bca83ada0d026e9`.
- LoongArch64, SHA-256 del ZIP `75eacaca9fc386dd7a8bf0d2e546095d8b4aafd65e256514b19eb46ea98d8649`. El firmware de la prueba usa el SHA-256 `572759adf3285d5c9583ea294dd78786bbaca0a2347d56d08e5a028954fee2cd`.

[Compilación y arranque POWER y LoongArch64](https://github.com/Dirix24/Kernel-NC/actions/runs/47537615767) y [CI funcional del mismo artefacto](https://github.com/Dirix24/Kernel-NC/actions/runs/47539888851).

Las seis imágenes experimentales superaron una prueba adicional de dos procesos fijados a vCPU distintas y comprobación de cálculo determinista. Las imágenes y sus SHA-256 se conservaron. [CI ARM64, RISC-V, x86 y ARM32](https://github.com/Dirix24/Kernel-NC/actions/runs/47545060866) · [CI POWER y LoongArch64](https://github.com/Dirix24/Kernel-NC/actions/runs/47545060878).
