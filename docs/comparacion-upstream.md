# Comparación AMD64 con Linux upstream

`scripts/build upstream` comprueba la misma firma OpenPGP, huella y SHA-256 que el paquete Alpha. Compila el `x86_64_defconfig` original de Linux 6.12.120 con `bzImage`. El artefacto conserva la configuración y sus hashes. El candidato conserva todas sus opciones y el parche aplicado al empaquetado Debian.

`scripts/bench-amd64 DIR_UPSTREAM DIR_KERNEL_NC BUSYBOX_ESTATICO SALIDA` verifica ambos artefactos y ejecuta tres arranques por kernel en orden alternado. Usa el mismo anfitrión, QEMU TCG, modelo `qemu64`, 2 vCPU, 1024 MiB y el mismo initramfs. La carga CPU procesa 400 MiB mediante SHA-256 en dos procesos. La carga de memoria repite doce veces la sonda de 64 MiB con copia en escritura. El registro conserva tiempos medidos por el invitado en centésimas de segundo, CPU y versión de QEMU del anfitrión, versión de cada kernel, RAM útil, hashes y la diferencia de configuración. `medians.tsv` informa la mediana de la duración y el cambio porcentual. Un valor positivo representa una mayor duración para Kernel-NC.

La comparación permite ver el efecto total de los perfiles en estas cargas pequeñas. TCG, la planificación del anfitrión y las diferencias de configuración impiden atribuir una diferencia a una opción concreta. Pendiente repetir en hardware Intel y AMD con las mismas versiones de compilador, kernel y configuración, y con registro de temperatura y frecuencia. Esta prueba no fija umbrales de rendimiento ni sustituye las comprobaciones funcionales.

El trabajo de GitHub Actions `upstream-benchmark` ejecuta la comparación en el PR de rendimiento. Linux 6.12.120 sigue siendo la revisión publicada de la serie LTS 6.12 y el código upstream sigue fijado por firma y hash. [Kernel.org](https://www.kernel.org/)
