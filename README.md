# NomOS Assets

This is the public distribution repository for finished, approved NomOS
artwork. Only distributable assets, runtime metadata, licensing, consumer
documentation and packaging belong here. Keep all development and review
material private, including on branches and in pull requests.

Existing consumers can read `themes/<slug>/backgrounds/` unchanged.
Atmosphere lives separately under `atmosphere/delivery/`. The pinned input
provides these packages on x86_64-linux and aarch64-linux.

| Package | Contents |
|---|---|
| standard | Current family backgrounds under the original themes paths |
| atmosphere | Inlet, Boreal Crystal, Boreal Pass and small desktop previews |
| manifest | Full version 1 JSON catalogue, also exposed as lib.artwork |

Both image packages contain a scoped [artwork.json](artwork.json). Resolve
paths relative to its directory. Use stable IDs, family, series and phase
for selection. NomOS handles scheduling locally.

See [LICENSE](LICENSE) and [PROVENANCE.md](PROVENANCE.md) for terms.
