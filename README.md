# NomOS Assets

This is the public distribution repository for finished, approved NomOS
artwork. [REPOSITORY.md](REPOSITORY.md) defines what belongs here.

Existing consumers can read `themes/<slug>/backgrounds/` unchanged.
Atmosphere lives separately under `atmosphere/delivery/`. The pinned input
provides these packages on x86_64-linux and aarch64-linux.

| Package | Contents |
|---|---|
| standard | Current family backgrounds under the original themes paths |
| atmosphere | Inlet, Boreal Crystal, Boreal Pass and small desktop previews |
| applications | Daybreak hicolor application icons and NomCal calendar faces |
| manifest | Full version 1 JSON catalogue, also exposed as lib.artwork |

All image packages contain a scoped [artwork.json](artwork.json). Resolve
paths relative to its directory. Use stable IDs, family, series and phase
for selection. NomOS handles scheduling locally.

Daybreak supplies 16, 24, 32, 48, 64, 128 and 256 px PNGs under
`share/icons/hicolor/<size>x<size>/apps/`. Resolve application names through
the desktop's chosen theme first. The date-free calendar is the default.
Optional local days 1 through 31 live in `share/nomos/daybreak/calendar/<day>.png`.

See [LICENSE](LICENSE) and [PROVENANCE.md](PROVENANCE.md) for terms.
