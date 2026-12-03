# Tareas pendientes

| Prioridad | Tarea | Criterio de aceptación |
| --- | --- | --- |
| 1 | Validar AMD64 Universal con módulos VirtIO | CI valida hashes, arranca la imagen empaquetada y completa las pruebas de módulos, almacenamiento y red. |
| 2 | Preparar el arranque de medios live | Validar ISO 9660, SquashFS y OverlayFS con un initramfs mínimo y arranque UEFI en QEMU. |
| 3 | Verificar instalación y recuperación Debian | Instalar, arrancar, volver al kernel anterior y retirar el paquete en una VM. |
| 4 | Evaluar estabilidad y seguridad | Verificar la configuración efectiva y ejecutar pruebas de presión de memoria y almacenamiento con métricas reproducibles. |
| 5 | Ampliar la matriz de hardware | Probar AMD64 físico. Preparar compilación y arranque de ARM64 y RISC-V en ramas separadas. |

Para reanudar, revisa los resultados de GitHub Actions y toma la primera tarea con criterios pendientes. Registra el enlace de CI o la evidencia de hardware antes de cerrar cada tarea. Revisa las nuevas revisiones de Linux 6.12 LTS en cada ciclo.
