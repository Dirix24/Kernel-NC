# Hoja de ruta

1. **Fundación**. Estructura, licencia, documentación y Linux 6.12 LTS fijado.
2. **AMD64 Universal**. Validar la compilación y el arranque en QEMU antes de publicar 0.1.0 Alpha.
3. **Perfiles y validación**. Probar carga de módulos, discos, red, instalación, desinstalación y recuperación. Establecer una referencia de rendimiento con Linux upstream antes de introducir optimizaciones. Incorporar Desktop, Lite, Performance, Server, Robotics, Embedded, Portable, Secure y Realtime según se validen.
4. **Automatización**. Ampliar CI, compilación cruzada, pruebas de reproducibilidad, benchmarks y mantenimiento de Linux 6.12 LTS.
5. **Más arquitecturas**. Incorporar ARM64 y RISC-V primero. Evaluar después x86 de 32 bits, ARM32, PowerPC, LoongArch y s390x.
6. **Integración**. Evaluar Ruist OS, MAJIX OS, UniServer y plataformas de robótica después de validar la base.
7. **Ingeniería avanzada**. Incorporar parches propios con pruebas comparativas y responsable de mantenimiento.
