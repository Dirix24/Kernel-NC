# Investigación del stall RCU en AMD64

Incidencia abierta. El aviso original de `rcu_preempt` apareció en QEMU TCG con cuatro vCPU antes de iniciar el espacio de usuario. El temporizador no despertó la tarea RCU y otra VM estaba activa en el mismo anfitrión. La concurrencia es una condición observada. La causa del aviso sigue sin demostrar. [Incidente y reensayos](pruebas-fisicas-amd64.md#avisos-rcu)

## Reproducción controlada

Preparar un anfitrión de laboratorio, mantener activos los avisos RCU del kernel y el supervisor del repositorio y usar el mismo paquete, perfil `multicore`, QEMU TCG, cuatro vCPU, 2048 MiB y NVMe. Verificar los manifiestos antes de cada serie. Ejecutar tres arranques y cargas de 180 segundos por escenario con `scripts/check-amd64`, usando un directorio de artefactos independiente por repetición. Reservar la prueba de dos horas para confirmar cambios de comportamiento observados.

| Serie | Variable controlada |
| --- | --- |
| TCG solo | Una VM, CPUs disponibles sin carga competidora deliberada. Conservar afinidad y presión observada. |
| TCG con contención | Mismo perfil y afinidad del invitado. Acotar a 180 segundos una carga CPU externa dentro del conjunto de CPUs del laboratorio. Anotar cuándo comienza y termina. |
| KVM si está disponible | Comparación con el mismo paquete y topología, sin carga externa. Requiere un lanzador de laboratorio compatible, ya que el script habitual fija TCG. Marcar pendiente si no hay acceso. |

Guardar serie completa, retorno del supervisor, versión de QEMU, commit, paquete, configuración, CPU y afinidad del anfitrión. Recoger series temporales de utilización y presión de CPU del anfitrión, por ejemplo con `pidstat -t` y `/proc/pressure/cpu`, junto con marcas temporales UTC. Conservar las trazas RCU, avisos de temporizador, CPU y tareas implicadas y si hay bloqueos de E/S o pérdida de red. No ejecutar la presión deliberada en el anfitrión de uso habitual.

Comparar los avisos con la ventana de espera de las vCPU. Si aparecen solo con presión y coinciden con vCPU privadas de ejecución, repetir bajo el mismo límite y con el anfitrión aislado para confirmar la asociación. Si aparecen sin presión o en KVM, conservar las trazas y estudiar la ruta del kernel y temporizadores con el mismo binario. Ninguna serie sin avisos identifica por sí sola la causa de la incidencia previa.

[Resistencia Alpha 3](https://github.com/Dirix24/Kernel-NC/actions/runs/47308545322/artifacts/15839013694) · [Resistencia RC1](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513/artifacts/15840406829)
