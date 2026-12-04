# Kernel-NC AMD64 RC1 de laboratorio

Paquete Debian `6.12.120-0.1.0~beta1.secure1`, compilado en `973307ef6c5affd4350e41cc670106344cf13ca1`. SHA-256 de la imagen Debian: `e150a252bf5ba3c1ece7cfbf42e21a7b2c6d18f5c0a18735e46a7e77617c02cf`. La RC reutiliza los bytes del artefacto probado. La compilación con una clave nueva produce otra imagen y exige otra validación. [Artefacto original](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513/artifacts/15831283466)

## Antes de arrancar

1. Usa un equipo dedicado, una copia de seguridad y un medio de recuperación Debian verificado. Desde el menú UEFI o GRUB, arranca el Debian anterior y registra `uname -r` y el estado de Secure Boot. Conserva su entrada, paquete, initramfs y cadena de confianza.
2. Descarga el paquete y el manifiesto desde GitHub Releases. Ejecuta `sha256sum --strict -c SHA256SUMS`. Contrasta el hash de imagen con el indicado arriba y confirma `Architecture: amd64` con `dpkg-deb -f ./linux-image-*.deb Architecture`. Abre el [informe de laboratorio](pruebas-fisicas-amd64.md) para el inventario previo.
3. Ensaya primero en una máquina virtual con copia desechable del disco y las variables UEFI. En un equipo dedicado, usa un medio externo y selección de arranque manual. Con Secure Boot activo, continúa solo si el laboratorio ya dispone de una ruta de confianza autorizada para la imagen. Si falta, registra ese escenario como NO PROBADO.
4. Si el operador decide instalarlo en Debian del equipo dedicado, simula desde el directorio del paquete con `apt -s install ./linux-image-*.deb`. Revisa que se conserve el kernel Debian y que el paquete cumpla las dependencias del sistema. Ejecuta manualmente `sudo apt install ./linux-image-*.deb` únicamente tras confirmar la simulación y el retorno a Debian. Revisa las entradas resultantes antes de reiniciar. La prueba de CI instaló el paquete sobre Debian en una VM y volvió al kernel Debian anterior.

## UEFI con Secure Boot

El paquete contiene un kernel con módulos firmados. Para arrancar bajo Secure Boot, prepara una UKI con el `bzImage` exacto, el initramfs del entorno de destino y su línea de comandos revisada. En un laboratorio Debian, `ukify build --linux "$bzimage" --initrd "$initramfs" --cmdline "$cmdline" --output unsigned.efi` agrupa estos componentes. El initramfs debe corresponder al release de Kernel-NC e incluir los módulos firmados requeridos para el disco raíz. Revisa su lista con `lsinitramfs`. Usa un initramfs de prueba controlado para el arranque desde medios externos. Mantén identificadores de disco y secretos fuera de cualquier UKI que se vaya a compartir.

Firma la UKI con el certificado UEFI autorizado del operador y verifica la salida:

```bash
sbsign --key "$efi_key" --cert "$efi_cert" --output kernel-nc.efi unsigned.efi
sbverify --cert "$efi_cert" kernel-nc.efi
```

Prueba primero la UKI con variables desechables en OVMF, con los casos autorizado y ajeno. En el laboratorio físico, usa una entrada o medio independiente y conserva las claves y la entrada Debian. Si falla el arranque, selecciona Debian desde el menú de firmware o GRUB. Comprueba `uname -r`, Secure Boot y acceso al disco y la red antes de retirar manualmente el paquete experimental. Si falla el retorno, usa el medio Debian verificado y conserva los registros disponibles. El CI verificó el retorno a Debian con UEFI convencional. Falta su comprobación física bajo Secure Boot.

## Custodia, rotación y revocación

- **EFI.** Mantén la clave de firma de distribución bajo custodia del operador, fuera de GitHub, preferiblemente en un token o servicio de claves aprobado. Publica el certificado público y su huella solo tras aprobar esa cadena. Prueba la rotación con variables de laboratorio y confirma que sigue arrancando Debian antes de retirar confianza antigua. En caso de compromiso, retira la confianza o aplica la revocación mediante la política del administrador de plataforma, prueba el arranque de recuperación y vuelve a publicar con una clave autorizada.
- **Módulos.** Usa una identidad distinta de EFI. Esta RC conserva la clave de módulos efímera de CI, cuya parte pública está integrada en el kernel. Usa los módulos empaquetados. La RC no proporciona una clave persistente para DKMS. Para distribuir con una clave estable, firma fuera de CI con una clave protegida y registra la huella X.509 pública, genera un candidato distinto y repite las pruebas. Rota o revoca un firmante comprometido retirándolo de la confianza del nuevo kernel, actualizando imagen y módulos juntos y verificando el rechazo de la firma antigua. Añadir una clave EFI al firmware no concede automáticamente confianza a módulos.
- **CI.** Genera solo claves de prueba efímeras, limita su uso a la ejecución y conserva únicamente certificados públicos, hashes, binarios permitidos y registros. [Firma de módulos de Linux 6.12](https://docs.kernel.org/6.12/admin-guide/module-signing.html)

## Aceptación

| Nivel | Criterios objetivos | Estado |
| --- | --- | --- |
| Beta | Fuente y paquete verificables, compilación AMD64, cinco perfiles virtuales, negativos de paquete con evidencia. | APROBADO |
| RC de laboratorio | Artefacto fijo y recuperable, UEFI Live y recuperación Debian en VM, Secure Boot y rechazo de UKI ajena, firma de módulos y Lockdown, al menos 7.200 segundos en cada carga con detector RCU y registros. | APROBADO en VM |
| Stable | RC y registros físicos Intel y AMD con dispositivos y firmware, temperaturas y suspensión, red y almacenamiento, retorno real a Debian bajo la política Secure Boot, custodia y rotación de claves validadas e incidencia RCU tratada con evidencia. | BLOQUEADO |

[CI del candidato](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513) · [Resistencia y manifiesto](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513/artifacts/15840406829) · [Incidencia RCU](pruebas-fisicas-amd64.md#avisos-rcu)

### Ensayo local y operativo de rotación

El ensayo de OVMF provisiona dos instantáneas de variables desechables. La primera confía en el firmante original y rechaza el alternativo. La segunda conserva ambas identidades en `db` y coloca la original en `dbx`. Arranca la UKI del firmante nuevo y exige el rechazo de la original, incluso con su certificado aún presente en `db`. El ensayo usa una clave de plataforma separada y valida el resultado de la política preconfigurada. La aplicación autenticada del cambio por el firmware del equipo y su recuperación forman parte del ensayo del operador.

Antes de una rotación real, registrar las huellas SHA-256 de los certificados públicos, quién tiene custodia, las copias cifradas verificadas y el método de recuperación. Comparar huellas por un canal independiente. Ensayar el cambio en un equipo dedicado, confirmar arranque del candidato y Debian con la clave autorizada, y retirar o revocar la confianza antigua solo tras comprobar el retorno. Usar la política UEFI de esa plataforma para aplicar la actualización. Para módulos, una clave diferente requiere una imagen con la confianza nueva y sus módulos con firma compatible, más pruebas de carga y rechazo. La auditoría CI comprueba que los módulos empaquetados declaran el mismo identificador que la sonda de confianza. La VM prueba que el kernel acepta esa identidad y rechaza la ajena y la ausencia de firma.
