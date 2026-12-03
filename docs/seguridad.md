# Protección de memoria en AMD64

El fragmento `architectures/amd64/hardening.config` exige KASLR, protección reforzada de pila, pilas con páginas de guarda y permisos estrictos de escritura y ejecución para kernel y módulos. También activa comprobaciones de copia hacia y desde espacio de usuario, fortificación de operaciones de memoria y protección y aleatorización de listas libres del asignador slab.

La compilación compara cada requisito con la configuración efectiva tras `olddefconfig` y falla si Kconfig descarta alguna opción. GitHub Actions conserva la configuración y prueba el arranque con ella. Los valores constatan las opciones de compilación. Quedan pendientes las pruebas de comportamiento y el coste bajo presión de memoria.

[Documentación de autoprotección del kernel](https://docs.kernel.org/6.12/security/self-protection.html)

La prueba de arranque ejecuta `tests/memory.c` dentro del invitado. Recorre 64 MiB de memoria anónima para comprobar que empieza a cero, escribe una marca en cada página y ejecuta `fork`. El hijo verifica y modifica su copia, y el padre comprueba que mantiene todos los valores originales. Esta prueba funcional de copia en escritura es acotada y detecta regresiones básicas. Las pruebas sostenidas de presión de memoria se mantienen como tarea pendiente.
