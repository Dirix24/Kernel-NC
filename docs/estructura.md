# Estructura / Repository layout

| Directorio | Responsabilidad / Responsibility |
| --- | --- |
| `architectures/` | Fragmentos Kconfig y guías de plataforma / Platform Kconfig fragments and guides |
| `profiles/` | Configuración compartida y selección explícita de CI / Shared profiles and explicit CI selection |
| `patches/` | Parches locales acotados / Narrowly scoped local patches |
| `scripts/` | Compilación, empaquetado y comprobaciones / Build, packaging and verification |
| `tests/` | Pruebas y utilidades de validación / Tests and validation fixtures |
| `upstream/` | Versión y manifiesto de Linux / Linux version and checksum manifest |
| `docs/` | Guías y evidencias / Guides and evidence |
| `.github/` | Automatizaciones de CI y publicación verificada / CI and verified publication workflows |

El árbol Linux íntegro se descarga fuera del árbol versionado y se verifica antes de compilar. El repositorio conserva los fragmentos de configuración, parches y automatización propios. MAJIX OS, Ruist OS y otras distribuciones integran kernel, módulos, firmware y arranque mediante su propio espacio de usuario. Para cambios de rutas, comprueba las referencias de scripts y CI antes de mover archivos.

The complete Linux source tree is downloaded outside tracked sources and verified before building. This repository tracks its own configuration fragments, patches and automation. Downstream distributions integrate the kernel, modules, firmware and boot chain with their own user space. Trace script and CI references before moving files.

## Compatibilidad / Compatibility

AMD64 tiene paquetes Debian y evidencia de arranque, almacenamiento, red, Secure Boot de laboratorio y audio virtual. El arranque físico de una ISO experimental anterior en el ASUS se registró por separado. AMD64 RC3 sigue retenida por la incidencia RCU de la ISO completa, el escritorio visible y la validación física. Las otras seis arquitecturas tienen perfiles QEMU con artefactos y pruebas funcionales. Su compatibilidad física y su política de firma siguen pendientes.

AMD64 has Debian packages and evidence for boot, storage, networking, laboratory Secure Boot and virtual audio. Physical boot of an earlier experimental ISO on the ASUS was recorded separately. AMD64 RC3 remains on hold pending the full-ISO RCU investigation, visible desktop and physical tests. The other six architectures have QEMU profiles with artifacts and functional tests. Physical compatibility and signed-distribution policy remain pending for those profiles.

[Evidencias / Evidence](evidencias-universal.md) · [RC3](https://github.com/Dirix24/Kernel-NC/blob/main/docs/rc3-amd64-evidencias.md) · [Contrato para distribuciones / Distribution integration](integracion-distribuciones.md) · [Licencia / License](../COPYING)
