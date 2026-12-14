# NomOS artwork production standard

This repository is the source of official distributed artwork. Keep one
approved Standard per preset and retain its alternate backgrounds in
`themes/<slug>/backgrounds/`. A new resolution, crop or encoding of a
Standard needs separate visual approval. Never redirect that path as part
of a collection release. The desktop owns wallpaper selection and time.

## Author a collection

1. Record the original, owner, licence and publication permission for each
   source and derivative in [PROVENANCE.md](PROVENANCE.md). Check rights to
   publish editable files separately. Preserve the actual inputs by digest.
2. Fix the camera, framing, horizon, permanent geometry, marks and seeds.
   Separate sky, terrain, light, reflections and texture as needed. Render
   each moment from this master. Avoid successive edits of rendered frames.
3. Produce a lossless sRGB master first. Deliver at least **3840 × 2160**
   for 16∶9 Atmosphere. Prefer a direct render from paths or procedural
   sources. If only raster art exists, record its native limit and present
   alternatives for approval before changing the original.
4. Keep one protected framing for every phase of each aspect ratio.
   Preserve shapes and texture. Review the whole desktop, scaled displays,
   extreme crops and native-pixel detail including skies, dark folds and
   fine edges. Require an approved extension if the crop loses focal points.
5. Test registration against permanent features. Compare fidelity with the
   lossless master and choose encoding per series. Check actual decode,
   storage and memory on the target backend. Use small previews in controls.
6. Keep cleared masters, seeds, masks, scripts, tool versions, checksums
   and registration results in source. Rebuild in a fresh directory and
   compare. Exclude intermediate images, review sheets, movies and archives
   from distribution. The installed desktop receives only static assets,
   previews, metadata and notices. It never runs studio tools.

## Publish

Use [the rendering recipes](atmosphere/README.md) and inspect the
[matched compositions](atmosphere/index.html). Add explicitly approved
items to tools/catalogue.py. Run `python3 tools/catalogue.py --write`
then review the [index](artwork.json) diff, verify it with
`python3 tools/catalogue.py` and build both packages. Confirm paths,
digests, dimensions, package separation and absence of studio material.
Confirm a prior consumer still sees its original Standard files. Publish
through a reviewed repository change and pin the reviewed revision in
NomOS. Keep scheduling, preferences and appearance policies in NomOS.

## Catalogue version 1

The index uses UTF-8 JSON. Reject unknown schema versions. Preserve item
IDs and phase keys across filenames and encodings. New incompatible
semantics require a new schema version. A pinned repository revision
identifies exact bytes. Never reuse an ID for different artwork.

- `presets` maps appearance slugs to families. `series` defines the stable
  series ID, family and display label. `phases` supplies the ordered time
  keys. The desktop assigns local start times.
- Each `artwork` entry supplies an opaque ID, kind, family, relative path,
  width, height, reduced aspect ratio, SHA-256 and provenance reference.
  Standard entries specify a preset and primary flag with null series and
  phase. Atmosphere entries reference one series, one phase and a preview.
  Each series must cover every phase exactly once.
- All paths are relative to the index directory. `standardPreviews` maps
  slugs to small previews used by the Atmosphere panel. These depict
  existing approved Standards. Index entries in each image package
  describe only files in that package. The standalone index covers both.
- First-party consumers use IDs and supplied paths. Never derive filenames
  from labels, clone a second catalogue into a UI toolkit, or infer a new
  series from an extra repository file. Historical Summer work is outside
  the current catalogue.
