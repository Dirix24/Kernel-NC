# Aislamiento de servicios mediante BPF en AMD64

Durante el arranque de Kernel-NC en Debian 13, systemd registró que `systemd-journald` solicitaba reglas IP pero el kernel carecía de soporte de firewall BPF en cgroups. El perfil Universal ahora habilita la llamada al sistema BPF y su integración con cgroups. El valor predeterminado mantiene desactivado BPF para procesos sin privilegios.

La compilación verifica que Kconfig conserva las opciones y el arranque mínimo comprueba que `kernel.unprivileged_bpf_disabled` vale 1 o 2 cuando existe. La validación en Debian debe volver a ejecutar el arranque y comprobar que las reglas se aplican al tráfico de una unidad con `IPAddressDeny=`.

[Controles de recursos y red de systemd](https://www.freedesktop.org/software/systemd/man/latest/systemd.resource-control.html)
