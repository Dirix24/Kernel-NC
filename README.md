# kernel-NC

kernel-NC 0.1.0 Alpha es una variante experimental de Linux mantenida por Dirix24 con asistencia de IA. Utiliza Linux 6.12.120 LTS y un perfil Universal para AMD64. El repositorio conserva la referencia upstream y descarga y verifica el código fuente antes de compilarlo.

| Ruta | Contenido |
| --- | --- |
| `upstream/` | Versión exacta de Linux |
| `architectures/amd64/` | Fragmento AMD64 |
| `profiles/` | Perfil Universal |
| `scripts/` | Verificación, compilación y prueba de arranque |
| `.github/workflows/` | Compilación, prueba y artefactos de CI |

Consulta la [guía de compilación, instalación y recuperación](docs/guia.md), la [hoja de ruta](ROADMAP.md), el [historial](CHANGELOG.md) y el [estado de validación](docs/validacion.md).

Los scripts y configuraciones de kernel-NC se distribuyen bajo GPL-2.0-only. Linux y sus componentes conservan sus licencias y créditos originales. Véanse [COPYING](COPYING) y los archivos SPDX y LICENSES del árbol upstream.
