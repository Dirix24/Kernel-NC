# Aislamiento de servicios mediante BPF en AMD64

Durante el arranque de Kernel-NC en Debian 13, systemd registró que `systemd-journald` solicitaba reglas IP pero el kernel carecía de soporte de firewall BPF en cgroups. El perfil Universal ahora habilita la llamada al sistema BPF y su integración con cgroups. El valor predeterminado mantiene desactivado BPF para procesos sin privilegios.

La compilación verifica que Kconfig conserva las opciones y el arranque mínimo comprueba que `kernel.unprivileged_bpf_disabled` vale 1 o 2 cuando existe. La validación en Debian debe volver a ejecutar el arranque y comprobar que las reglas se aplican al tráfico de una unidad con `IPAddressDeny=`.

[Controles de recursos y red de systemd](https://www.freedesktop.org/software/systemd/man/latest/systemd.resource-control.html)

## Resultado de referencia

[GitHub Actions 47011574264](https://github.com/Dirix24/Kernel-NC/actions/runs/47011574264) completó la compilación, el empaquetado y la comprobación de la política BPF durante el arranque en QEMU. Una VM Debian 13 arrancó el paquete de esa ejecución y registró `KERNEL_NC_SYSTEMD_IP_FIREWALL_OK`. La prueba envió un datagrama UDP de control a loopback y comprobó que la unidad con `IPAddressDeny=any` no podía entregarlo.

La prueba se puede repetir como root dentro de la VM que ejecuta Kernel-NC mediante `python3 tests/systemd-ip-firewall.py`. Todo el tráfico de prueba utiliza la interfaz de loopback del invitado.
