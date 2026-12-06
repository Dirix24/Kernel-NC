# Organización de ramas / Branch organization

## Español

- `main` es la referencia universal. `develop` conserva el mismo alcance y recibe PR de desarrollo general antes de promoverlos a `main`.
- Las siete ramas de plataforma conservan una sola carpeta en `architectures/` y las herramientas, pruebas y workflows de su perfil. Su compilación parte de ese checkout y de Linux upstream verificado.
- Para devolver un cambio de plataforma al árbol universal, abre un PR a `develop` con los commits pertinentes aplicados sobre una rama temporal creada desde `develop`. Excluye el commit de separación y las adaptaciones exclusivas de la rama.
- Para enviar una mejora desde `main` a una plataforma, crea una rama temporal desde la plataforma, revisa los archivos de cada commit candidato con `git show --stat SHA` y aplica los commits acotados con `git cherry-pick -x SHA`. Si un commit abarca varias plataformas, aplica manualmente el cambio pertinente y registra el SHA de origen. Conserva los filtros locales de CI y la portada.
- Antes de abrir el PR hacia la plataforma, comprueba con `git ls-tree --name-only HEAD:architectures` que solo aparece su directorio. Revisa el diff, la selección de compilador y Kconfig, las referencias de CI y los enlaces. Las fusiones completas desde ramas universales pueden reintroducir plataformas y están excluidas de este flujo.
- Elimina ramas temporales verificando antes el HEAD remoto, los PR abiertos y el respaldo de registros. Conserva la rama histórica `validation/amd64-alpha3-evidence` junto con el PR #15.

## English

- `main` is the universal source of record. `develop` has the same scope and receives shared development PRs before promotion to `main`.
- Each of the seven platform branches keeps one directory under `architectures/` and its own build tools, fixtures and workflows. Builds use that checkout and verified upstream Linux.
- To upstream platform work, open a PR into `develop` with the relevant commits applied to a temporary branch based on `develop`. Exclude the split commit and branch-only adaptations.
- To bring a change from `main` to a platform, start a temporary branch from that platform, inspect each candidate using `git show --stat SHA`, and apply scoped commits with `git cherry-pick -x SHA`. For changes spanning multiple platforms, port the relevant changes and record the source SHA. Preserve local CI filters and the platform landing page.
- Before opening a platform PR, use `git ls-tree --name-only HEAD:architectures` to confirm that only its directory is present. Review the diff, toolchain and Kconfig selection, CI references and links. Whole-branch merges from universal branches can restore other platforms and are excluded from this process.
- Before deleting a temporary branch, check its remote tip, open PRs and evidence backups. Retain the historical `validation/amd64-alpha3-evidence` branch and PR #15.

## Protección y revisión / Protection and review

La consulta pública del 6 de diciembre de 2026 no mostró protección activa para `main` ni `develop`. El procedimiento acordado requiere revisar los PR y sus comprobaciones. La activación de reglas de protección corresponde a un administrador.

The public API showed no active protection for `main` or `develop` on 6 December 2026. Project practice requires reviewing PRs and their checks. A repository administrator can enable protection rules.
