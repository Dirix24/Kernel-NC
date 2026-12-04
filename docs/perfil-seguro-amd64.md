# Perfil seguro AMD64 experimental

`scripts/build secure-deb` añade `architectures/amd64/secure.config` a la configuración universal y rechaza cualquier requisito descartado por Kconfig. El sufijo `-secure-kernel-nc-alpha` da al paquete y al árbol de módulos una identidad distinta. La política fuerza Lockdown en modo integridad desde el inicio y exige una firma de módulo de confianza con verificación SHA-256. El flujo normal de Alpha sigue compilando en modo `deb`.

El kernel genera un certificado de build independiente. Solo su parte pública queda integrada. El script elimina la clave privada al salir y verifica que no se empaquete antes de publicar binarios de CI. Las sondas de prueba usan el mismo módulo con la firma de build, con una clave ajena efímera y sin firma. Las claves de UEFI se crean aparte y se inscriben exclusivamente en copias desechables de las variables de OVMF. Este perfil de ensayo no define las claves de distribución de una Beta. Una compilación con una nueva clave efímera cambia el binario. La comparación reproducible de Alpha 3 usa su perfil habitual.

En la UKI autorizada, el invitado verifica que Secure Boot está activo, que Lockdown indica integridad y que rechaza volver a `none`. Carga y retira la sonda autorizada y exige un error de clave para las otras dos variantes. OVMF debe rechazar una UKI firmada con una clave ajena. La validación funcional, la recuperación Debian y UEFI Live usan el mismo paquete de la rama del perfil seguro. La recuperación de CI comprueba el kernel Debian anterior en UEFI convencional. Para la prueba física bajo Secure Boot deben conservarse la entrada y la confianza del arranque Debian.

[Documentación de firma de módulos de Linux 6.12](https://docs.kernel.org/6.12/admin-guide/module-signing.html)
