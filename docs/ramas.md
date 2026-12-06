# Organización de ramas / Branch organization

## Español

- `main` reúne todas las plataformas y los cambios revisados.
- `develop` coordina cambios generales. Basa los cambios en su estado actualizado y usa un PR a `develop`; promueve los cambios revisados a `main` mediante otro PR.
- Las siete ramas de arquitectura llevan el árbol universal y su portada específica. Basa cambios de plataforma en su rama, localiza configuraciones en `architectures/<plataforma>/` e integra por PR en `develop` antes de promoverlos.
- Usa ramas temporales con alcance concreto. Antes de eliminarlas, verifica que su HEAD es ancestro de `main`, que carecen de PR abiertos como origen o destino y que los registros relevantes están respaldados.

Después de integrar, haz `git fetch origin`. Si la rama solo está atrasada, sincronízala con `git merge --ff-only origin/main`. Si contiene su portada propia o cambios pendientes y ya diverge, abre un PR de sincronización desde `main`; revisa el diff, conserva la portada específica y resuelve conflictos por commits ordinarios. Mantén registros de CI, manifests y etiquetas. Usa `[skip ci]` solo para cambios exclusivamente documentales cuando el repositorio no necesite una comprobación obligatoria.

## English

- `main` carries all platforms and reviewed changes.
- Use `develop` for shared development. Branch from its updated tip and open a PR into `develop`; promote reviewed changes to `main` through another PR.
- Architecture branches carry the universal tree and a platform-specific landing page. Base platform work on the relevant branch, keep platform settings in `architectures/<platform>/`, review the changes in `develop`, then promote them.
- Use narrowly scoped temporary branches. Delete a branch only after confirming that its tip is reachable from `main`, that it is neither the source nor the target of an open PR, and that relevant evidence is backed up.

After integration, fetch the remote. Use `git merge --ff-only origin/main` when the branch is only behind. If the branch diverged because it has a platform landing page or outstanding work, use a synchronization PR from `main`, review the diff and retain the platform page. Keep tags, manifests and CI evidence. Use `[skip ci]` for documentation-only changes when no required check is needed.

## Protección y revisión / Protection and review

La consulta pública del 6 de diciembre de 2026 mostró `protected: false` y ninguna regla activa para `main` y `develop`. El procedimiento acordado es revisar el PR y sus comprobaciones antes de fusionar. Las reglas propuestas para ambas ramas exigen PR, impiden el borrado y el force-push, y permiten sincronización mediante commits de integración. Activarlas requiere permisos de administración.

Para eliminar una rama temporal, verifica su puntero remoto, comprueba `git merge-base --is-ancestor origin/RAMA origin/main`, revisa PR abiertos y conserva los registros y artefactos relevantes fuera de la rama. Vuelve a verificar el puntero antes de borrar. Un fallo de autenticación detiene el borrado.

The public API showed `protected: false` and no active rules for `main` and `develop` on 6 December 2026. Review PRs and their checks before merging. The proposed rules require PRs and block deletions and force pushes on both branches. A repository administrator must activate them. Before deleting a temporary branch, verify its latest remote tip and ancestry, check open PRs and preserve relevant evidence outside the branch.
