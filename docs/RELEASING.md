# Releasing

1. `make release-source MSG="fix: what changed"` commits the source, without the regenerated ReadMenator artifacts.
   Write one per change: these subjects are the changelog.
2. `deploynator release --type test --project .` runs the tests and `make release-docs`, commits the regenerated
   artifacts by themselves, tags and pushes. Run alone, with nothing committed before it, it finds no commit since the
   last tag: that is why every changelog said "No changes recorded".
3. `make signing-check`.

`CHANGELOG.md` holds the last release, `docs/RELEASES.md` all of them (`make changelog`).

## Signing (once per clone)

    ssh-keygen -t ed25519 -f ~/.ssh/freedom_signing
    make signing-setup KEY=~/.ssh/freedom_signing.pub

From then on every commit and tag of this clone is signed, those of the deployer included. Add the same public key to
GitHub as a *signing key* so that it shows them as verified. Git history before the first signed tag stays unsigned.

## Parity in a release

`make parity-publish` writes the score, the corpus size and the version of the reference browser to
`docs/PARITY.md`; `make parity-gate` fails when a page got worse than `tests/parity/baseline.tsv` allows. CI runs it.
