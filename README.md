# ITK fork of Teem

This repository is the [InsightSoftwareConsortium](https://github.com/InsightSoftwareConsortium)
maintenance fork of [Teem](https://teem.sourceforge.net/), used to produce the
NrrdIO distillation vendored into ITK at `Modules/ThirdParty/NrrdIO/`.

Upstream primary: `https://sourceforge.net/p/teem/teem.git/` (branch `main`),
maintained by Gordon Kindlmann. Upstream review latency can be long, so this
fork carries an overlay of ITK-needed fixes that have been submitted upstream
but not yet accepted. **Upstream first, overlay second**: every overlay commit
must correspond to a submission on SourceForge; the overlay is a queue, not a
divergent fork.

## Branches

| Branch | Role |
|---|---|
| `welcome` | Default branch: this README only. |
| `main` | Fast-forward-only mirror of SourceForge `main`. Never carries local commits. |
| `for/itk-teem-main-<shaN>` | Branch-anchored overlay: SourceForge `main` tip plus pending ITK fixes. `<shaN>` is the overlay tip commit. |
| `for/itk-nrrdio-<teem-shaN>` | Generated NrrdIO distillation produced from the overlay at `<teem-shaN>`. This is the branch ITK's `UpdateFromUpstream.sh` imports. |

Anchors are branches, never tags (a same-named branch+tag pair is an ambiguous
ref and breaks the import tooling). Anchor branches are protected against
deletion and force-push; a new anchor branch is created for each update.

## Update procedure

1. Fetch SourceForge `main` and fast-forward this fork's `main`.
2. Rebase the overlay onto the new `main` tip, dropping any commit upstream
   has accepted. Push as a new `for/itk-teem-main-<new-shaN>` branch.
3. Regenerate NrrdIO from the overlay:

   ```sh
   cd NrrdIO   # checkout of the previous for/itk-nrrdio-* branch
   TEEM_SRC_ROOT=/path/to/this/fork ./0-gen.sh itk
   ```

4. Commit the regenerated tree as `for/itk-nrrdio-<teem-shaN>` where
   `<teem-shaN>` is the overlay commit it was generated from; push.
5. In ITK, set `tag=` in `Modules/ThirdParty/NrrdIO/UpdateFromUpstream.sh` to
   the new branch and run it (see ITK's
   `Documentation/docs/contributing/updating_third_party.md`).

See ITK's `Documentation/Maintenance/ThirdPartyForkConventions.md` for the
naming conventions this fork follows.
