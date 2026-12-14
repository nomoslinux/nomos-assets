# NomOS Assets

Official NomOS wallpapers, editable artwork and offline production recipes.
[Production standard](ARTWORK.md) · [Catalogue](artwork.json) · [Atmosphere](atmosphere/README.md)

## Product integration

Existing consumers can keep reading `themes/<slug>/backgrounds/` unchanged.
Atmosphere lives separately under `atmosphere/delivery/`. The pinned input
also exposes these outputs on x86_64-linux and aarch64-linux.

| Package | Contents |
|---|---|
| standard | Current family backgrounds under the original themes paths |
| atmosphere | All three five-moment series and small native previews |
| manifest | Full version 1 JSON catalogue, also exposed as lib.artwork |

Both image packages have a scoped artwork.json and notices at their root.
NomOS provides image URLs and metadata to the native UI, manages opt-in
scheduling and applies the selected file locally. No rendering tools or
network requests are needed to select a wallpaper.

## Licensing and provenance

The repository-level LICENSE covers material for which the repository has the
right to grant that licence. It does not replace source-specific attribution
or licence obligations for third-party assets.

Every distributable asset must have its source, author/owner, and licence
status recorded in [PROVENANCE.md](PROVENANCE.md). Assets whose rights are
unclear should be removed or replaced rather than distributed on assumption.
