# Aceptación de Kernel-NC 1.0 Stable AMD64

La decisión se toma sobre el commit, la huella SHA-256 y la cadena de firma de un único candidato. Un resultado de otro binario sirve como historial. Las claves efímeras hacen que dos compilaciones seguras tengan identidades distintas, aunque compartan código y configuración.

| Tipo | Criterio y evidencia exigida | Estado |
| --- | --- | --- |
| Automático | Compilación AMD64, manifiesto verificado, auditoría de perfil y rechazo antes de publicar si falla la auditoría. | Verificar sobre cada candidato. |
| Automático | Cinco perfiles, NVMe, SATA, USB, Ethernet, memoria, UEFI Live y recuperación Debian tras instalación aislada. | Aprobado en [RC1](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513). Las compilaciones posteriores tienen CI y huellas propios. |
| Automático | OVMF Secure Boot, UKI autorizada y ajena, Lockdown en integridad y carga o rechazo de módulos según firma. | Aprobado en [RC1](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513). |
| Automático | Al menos 7.200 s por carga de CPU, memoria, NVMe y red sobre el binario que se va a distribuir. Guardar logs, configuración y manifiesto. | RC1 completó 7.201 s. [Evidencia exacta](https://github.com/Dirix24/Kernel-NC/actions/runs/47313026513/artifacts/15840406829). |
| Físico | Arranque del candidato exacto en Intel y AMD con Secure Boot activo y retorno al kernel Debian desde el menú de firmware, con respaldo y medio de emergencia verificado. | NO PROBADO. |
| Físico | NVMe, SATA, USB, Ethernet, Wi-Fi, GPU, audio, Bluetooth, firmware, temperatura y suspensión o reanudación. Capturar función observada y resultados después de reanudar, con un informe por equipo. | NO PROBADO. [Procedimiento](pruebas-fisicas-amd64.md). |
| Administrativo | Certificados públicos y huellas, custodia separada de claves EFI y de módulos, procedimientos de rotación y revocación y recuperación ejercitada con las claves del operador. | Pendiente. [Guía de custodia](release-candidate-amd64.md#custodia-rotación-y-revocación). |
| Incidencias | Conservar el incidente RCU y decidir su tratamiento con trazas comparables. | Abierto. [Expediente RCU](investigacion-rcu.md). |

Se mantiene [RC1 como prerelease](https://github.com/Dirix24/Kernel-NC/releases/tag/v0.1.0-rc1-amd64). El paquete de imagen publicado conserva SHA-256 `e150a252bf5ba3c1ece7cfbf42e21a7b2c6d18f5c0a18735e46a7e77617c02cf` y el commit compilado `973307ef6c5affd4350e41cc670106344cf13ca1`. Los criterios físicos y administrativos impiden declarar Stable.

El ensayo de laboratorio de rotación EFI verifica aceptación de la clave nueva y rechazo de la antigua registrada en `dbx`. La prueba usa claves efímeras y copias OVMF desechables. El estado administrativo requiere todavía custodia, rotación y revocación con la política real del operador. [Procedimiento de claves](release-candidate-amd64.md#ensayo-local-y-operativo-de-rotación)

## Evaluación de RC2 AMD64

El [candidato publicado](https://github.com/Dirix24/Kernel-NC/releases/tag/v0.1.0-rc2-amd64) completó 7.201 segundos en los cuatro trabajadores de resistencia. La [ejecución del paquete exacto](https://github.com/Dirix24/Kernel-NC/actions/runs/47510799204) aprobó la matriz de cinco VM, UEFI Live, recuperación Debian, OVMF Secure Boot, Lockdown y la política de firma de módulos. Persisten la validación física del candidato en Intel y AMD, la recuperación física bajo Secure Boot, la custodia operativa de claves y el aviso RCU previo sin causa demostrada. Estado de publicación: RC experimental.
