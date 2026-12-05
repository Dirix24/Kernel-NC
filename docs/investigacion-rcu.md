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

## Primer control con Alpha 2

Un arranque TCG sin carga externa deliberada usó la imagen original, QEMU 10.0.13, cuatro vCPU y 2048 MiB. Pasó CPU y red durante 182 segundos y memoria y NVMe durante 183 segundos. El registro serie tiene SHA-256 `aebfafed4585172428d96f1beb0a7196ca0ea679efb1cfae8d8a65f85437a13e` y la telemetría de CPU del anfitrión `02112d21dc67cdefbd2782ff19ada989ad5e35171c23f2de5d32437be7441793`. Los registros completos se conservan en el directorio de trabajo `rcu-alpha2-control.lQhwIxq3`.

En el incidente histórico, los diez avisos del temporizador muestran `cpu=2 timer-softirq=3` sin incremento. Linux documenta que un contador inmóvil refuerza la hipótesis de un problema en la entrega o procesamiento del temporizador. Aquí faltan las trazas de planificación de la vCPU y de entrega del temporizador que permitan asignar la causa al anfitrión, QEMU o el huésped. [Documentación del detector RCU de Linux 6.12](https://docs.kernel.org/6.12/RCU/stallwarn.html)

## Observación con afinidad en runner alojado

El workflow AMD64 de observación reutiliza el artefacto exacto de la ejecución 47510799204. Ejecuta cuatro vCPU virtuales durante 120 segundos en dos runners independientes. Un caso conserva la afinidad del runner y el otro limita los hilos al primer CPU autorizado. Registra el límite y la afinidad. El detector RCU y el supervisor habitual permanecen activos. No genera presión adicional sobre equipos físicos del operador.

Es una comparación acotada sobre TCG. Para distinguir una regresión del invitado de los efectos de planificación siguen haciendo falta repeticiones, un anfitrión KVM autorizado y, si reaparece, la traza completa. Una pasada limpia no resuelve el aviso original.


## Comparación MAJIX RC3 con OVMF y cuatro vCPU

La ISO `591a74a0e1a062d2f5f9351d84e5a97b8f8ec1be5166162ffdb05339afb4a5ed` y la UKI `54e22b06aabd75aa5a472fd941472f85b3cd32a131a1c8876d2e7ce14e207019` se ejecutaron con QEMU TCG 10.0.13, Q35, SMM, 4096 MiB y cuatro vCPU. La primera ejecución emitió cuatro avisos RCU antes de completar la raíz Live. Mostró CPU 0 sin ticks, el temporizador del hilo RCU sin despertar y `pv_native_safe_halt` en la traza NMI.

La repetición con las mismas entradas y el runner de aquella ejecución llegó a la raíz Live, con HDA, USB Audio PCM, red, almacenamiento y Secure Boot activos. No emitió avisos RCU durante la observación. El proceso de observación terminó con estado 143 antes de confirmar el escritorio. El ensayo anterior de dos vCPU tampoco emitió avisos RCU y conservó el fallo de validación de Plasma.

Se ejecutaron dos controles secuenciales de 240 segundos con Q35, cuatro vCPU, 4096 MiB y OVMF Secure Boot. RC2 y el kernel de recuperación Debian 6.12.118 iniciaron la raíz Live sin avisos RCU. Cada control usó su propia UKI y claves de laboratorio efímeras. RC2 y RC3 comparten la configuración relevante de temporizadores, preempción y RCU. Debian difiere en frecuencia del tick y configuración de dynticks. El host carecía de acceso a KVM.

En la repetición sin avisos, Linux eligió TSC y el monitor informó LAPIC one-shot habilitado en CPU 0 y CPU 2. La muestra de ejecución y espera de los hilos QEMU pertenece a esa repetición; falta una captura equivalente durante el fallo. La evidencia establece una incidencia intermitente. Su atribución a Linux, TCG o a la interacción sigue abierta. [Candidato y resistencia exacta](rc3-amd64-evidencias.md).
