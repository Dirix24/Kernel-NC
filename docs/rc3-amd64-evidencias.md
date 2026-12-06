# Validación del candidato RC3 AMD64

- Versión Debian `6.12.120-0.1.0~rc3`, kernel `6.12.120-rc3-secure-kernel-nc-alpha`.
- Commit exacto de compilación `ab37cb7ebab9a2f853625a1d77a86808727e30c6`.
- SHA-256 de la imagen Debian `fe09ff94be9093d49e5f0a6425653c500e2112efb0fbd27defb14a4446663f78`.
- SHA-256 de bzImage `0bc790940342ba91c144e055571485b5b387e109f0e08d07b58bc96f81c9a324`.
- SHA-256 del manifiesto de compilación `9e7fb00dac9a1bc5b9b77b1a78b326498baa7310c3334563beb389d4e2e677b5`.

La [ejecución de creación](https://github.com/Dirix24/Kernel-NC/actions/runs/47545861404) aprobó UEFI Live, recuperación Debian, Secure Boot, Lockdown, firma de módulos y cinco perfiles QEMU. El perfil moderno exigió que el códec HDA se cargase automáticamente y que se registrasen dispositivos PCM de captura y reproducción. Las rutas de imagen y módulos del paquete son distintas de las de RC1, RC2 y Debian. El paquete general `linux-libc-dev` comparte nombre entre versiones y no es necesario para arrancar.

## Regresión Live reproducida

La copia experimental MAJIX contiene el bzImage exacto y registra SHA-256 de ISO `591a74a0e1a062d2f5f9351d84e5a97b8f8ec1be5166162ffdb05339afb4a5ed`. El arranque del medio por UKI autorizada en OVMF, con QEMU TCG 10.0.13, Q35, cuatro vCPU y 4096 MiB, emitió repetidamente avisos `rcu_preempt detected stalls` antes de completar la raíz Live. Los avisos clasificaban CPU 0 sin ticks y la traza mostraba `pv_native_safe_halt`, temporizador de RCU sin despertar y falta de ejecución del hilo RCU. La consola se conservó sin desactivar detectores. La prueba se detuvo y permanece fallida. El alcance es ese perfil virtual concreto; la causa y su relación con el incidente previo siguen abiertas.

La [resistencia separada](https://github.com/Dirix24/Kernel-NC/actions/runs/47568475936) verificó el SHA-256 del paquete exacto y completó 7.201 segundos en CPU, memoria, disco y red. Registró 18.848, 21.202, 4.912 y 6.972 rondas respectivamente. Un resultado positivo allí no elimina el fallo del medio Live con cuatro vCPU. La validación física de audio analógico, HDMI y reanudación del ASUS sigue pendiente. Estado de publicación RC3: retenida.


La repetición de la ruta Secure Boot, cambiando solo de cuatro a dos vCPU y conservando 4096 MiB, el medio y la UKI, llegó a usuariospace. Sus marcadores confirmaron HDA, USB Audio PCM, SquashFS, OverlayFS, ACL, xattrs, almacenamiento USB y VirtIO y red sin avisos RCU durante esas comprobaciones. Esto reduce el alcance de la reproducción observada y deja abierta su causa.

La entrada de recuperación de la misma ISO, arrancada por UEFI, llegó al objetivo gráfico con Debian `6.12.118+deb13-amd64`. El resultado pertenece al entorno virtual. El perfil moderno del CI del paquete también verificó reanudación QEMU. El host de laboratorio carecía de acceso a KVM y falta la prueba de altavoces reales.

Con dos vCPU, QEMU capturó 84.442 muestras HDA no nulas, estéreo a 44,1 kHz. El guion agotó 900 segundos sin confirmar una sesión Plasma ni una reproducción dirigida desde PipeWire. La prueba de escritorio permanece abierta. El resultado global de la ISO sigue siendo experimental.

## Controles posteriores de virtualización y escritorio

En CI, el [control de cuatro vCPU con initramfs mínimo](https://github.com/Dirix24/Kernel-NC/actions/runs/47575455582) aprobó TCG y KVM con el mismo paquete RC3. Cada acelerador aceptó imágenes autorizadas y rechazó imágenes ajenas y revocadas. Este control no carga la raíz Live de MAJIX. La reproducción local adicional de cuatro vCPU durante 240 segundos volvió a iniciar la ISO completa sin avisos RCU, conservando el incidente original como intermitente.

En la ISO Live, el diagnóstico Wayland confirmó procesos Plasma y reproducción por PipeWire. La captura HDA contiene nueve ventanas de 100 ms con energía dominante del tono de prueba de 500 Hz. KWin registró que no localizaba el nodo DRM para OpenGL y la captura seguía negra con puntero. En una segunda prueba diagnóstica, X11 emitió marcadores de Plasma y PipeWire, con captura negra antes de que terminara el proceso. Estos perfiles usan UKI de laboratorio y el mismo bzImage y raíz de la ISO RC3. El runner ahora comprueba también que la captura sea visible. La reproducción física en el ASUS y el arranque de la ISO completa sobre KVM siguen pendientes. RC3 permanece retenida.
