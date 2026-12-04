# Investigación del stall RCU en AMD64

Incidencia abierta. El aviso original de `rcu_preempt` apareció en QEMU TCG con cuatro vCPU antes de iniciar el espacio de usuario. El temporizador no despertó la tarea RCU y otra VM estaba activa en el mismo anfitrión. La concurrencia es una condición observada. La causa del aviso sigue sin demostrar. [Incidente y reensayos](pruebas-fisicas-amd64.md#avisos-rcu)

## Referencia original

El huésped usaba Alpha 2. La imagen del incidente coincide con el `bzImage` de Alpha 2 de SHA-256 `b0c8ab11862361e17bc06fc42d353d8e09def45811952273218881ae459830be`. El registro serie original `endurance/nvme-r2.log` se conserva en el espacio de trabajo con SHA-256 `bc8bbc70f06b5e98ed6c1c160ae235d63cbe017699b5cbf0a387a589d143a733`. El registro muestra el primer aviso a los 28,23 segundos, avisos repetidos y terminación de QEMU por el límite externo. La versión exacta de QEMU no figura en ese registro.

```text
[   28.230276] rcu: INFO: rcu_preempt detected stalls on CPUs/tasks:
[   28.281282] rcu: rcu_preempt kthread timer wakeup didn't happen for 21041 jiffies! g-1107 f0x0 RCU_GP_WAIT_FQS(5) ->state=0x402
[   28.312803] rcu: rcu_preempt kthread starved for 21075 jiffies! g-1107 f0x0 RCU_GP_WAIT_FQS(5) ->state=0x402 ->cpu=2
```

## Reproducción controlada

Preparar un anfitrión de laboratorio, mantener activos los avisos RCU del kernel y el supervisor del repositorio y usar el mismo paquete, perfil `multicore`, QEMU TCG, cuatro vCPU, 2048 MiB y NVMe. Verificar los manifiestos antes de cada serie. Ejecutar primero la comparación con Alpha 2 y repetirla de forma independiente con RC1, sin mezclar versiones dentro de una serie. Ejecutar tres arranques y cargas de 180 segundos por escenario con `scripts/check-amd64`, usando un directorio de artefactos independiente por repetición. Reservar la prueba de dos horas para confirmar cambios de comportamiento observados.

| Serie | Variable controlada |
| --- | --- |
| TCG solo | Una VM, CPUs disponibles sin carga competidora deliberada. Conservar afinidad y presión observada. |
| TCG con contención | Mismo perfil y afinidad del invitado. Acotar a 180 segundos una carga CPU externa dentro del conjunto de CPUs del laboratorio. Anotar cuándo comienza y termina. |
| KVM si está disponible | Comparación con el mismo paquete y topología, sin carga externa. Requiere un lanzador de laboratorio compatible, ya que el script habitual fija TCG. Marcar pendiente si no hay acceso. |

Guardar serie completa, retorno del supervisor, versión de QEMU, commit, paquete, configuración, CPU y afinidad del anfitrión. Recoger series temporales de utilización y presión de CPU del anfitrión, por ejemplo con `pidstat -t` y `/proc/pressure/cpu`, junto con marcas temporales UTC. Conservar las trazas RCU, avisos de temporizador, CPU y tareas implicadas y si hay bloqueos de E/S o pérdida de red. No ejecutar la presión deliberada en el anfitrión de uso habitual.

Comparar los avisos con la ventana de espera de las vCPU. Si aparecen solo con presión y coinciden con vCPU privadas de ejecución, repetir bajo el mismo límite y con el anfitrión aislado para confirmar la asociación. Si aparecen sin presión o en KVM, conservar las trazas y estudiar la ruta del kernel y temporizadores con el mismo binario. Ninguna serie sin avisos identifica por sí sola la causa de la incidencia previa.

[Resistencia Alpha 3](https://github.com/Dirix24/Kernel-NC/actions/runs/47308545322/artifacts/15839013694) · [Resistencia RC1](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513/artifacts/15840406829)
