# Contribuir a Kernel-NC

Para un cambio general, parte de `develop`. Para un cambio específico, parte de la rama de plataforma. Abre un PR por cambio comprobable y sigue el [flujo de ramas](docs/ramas.md). Indica la arquitectura, los requisitos de Kconfig y las pruebas afectadas. Revisa la configuración efectiva tras olddefconfig. Adjunta el commit, SHA-256, versión del compilador, configuración y registros de ejecución. Distingue compilación, ejecución virtual y hardware físico.

Conserva SPDX, atribuciones y licencias. El repositorio incluye configuraciones, scripts, parches y el identificador de la fuente upstream necesaria para construir los binarios. No añadas firmware sin revisar sus condiciones de redistribución, ni adjuntes claves privadas o identificadores personales.

## Evidencia para un perfil de arquitectura

Adjunta el manifiesto SHA-256, la configuración efectiva, la versión y los argumentos de QEMU, y la consola. Indica si el resultado acredita compilación, arranque, funcionamiento virtual o hardware físico. Reutiliza el artefacto verificado para pruebas adicionales cuando su contenido sea suficiente.

Para cambios de audio, conserva la identidad del kernel y del medio Live, y registra por separado la enumeración PCI, el códec asociado, las tarjetas ALSA, PCM y la sesión de audio. Un resultado QEMU requiere la configuración de dispositivos para poder reproducirse.

## Actualización / Update

Consulta el [flujo de ramas](docs/ramas.md), aporta logs vinculados al SHA-256 y distingue configuración, funcionamiento virtual y validación física.

Follow the [branch workflow](docs/ramas.md), tie logs to artifact checksums and distinguish configuration, virtual functionality and physical validation.

`git diff --name-only` ayuda a detectar cambios fuera del alcance del PR. Si cambias rutas, revisa sus llamadas en CI, scripts y documentación. Preserva la independencia respecto a distribuciones y escritorios. / Check PR scope with `git diff --name-only`, trace path references before moving files, and preserve independence from distributions and desktops.
