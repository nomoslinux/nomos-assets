# Atmosphere · Rendering recipes

[Inspect all three series and crop simulations](index.html) · [Standard catalogue audit](standards.md) · [Delivery files](delivery)

Follow the [NomOS artwork production standard](../ARTWORK.md).

## Three masters

**Inlet.** The original procedural [screen print](masters/print.js) comes from the NomOS design archive, original drawing revision b0af79742d511af0d8126667f8b49aae1955a378. The archived Inlet WebP matches the approved asset by SHA-256. The additional sky separation uses the same paths. A fixed seed places scratches, grass and needles. The 1600 × 1000 drawing coordinates render directly onto a 3840 × 2400 canvas. No pixel enlargement is involved. The [lighting recipe](masters/inlet.json) remains in its original 1920-unit coordinate system. The ink and sky coverage are sampled at full resolution. The feathered light mask controls the glint, with no power to redraw a shore. Golden hour equals the new print before encoding. The centre crop removes 120 rows at either edge. The full-height exports are retained in the build as tall/.

**Boreal · Crystal.** The accepted geometry remains the original 3840 × 2160 Boreal Dawn 1. Its exact ridge, branch structure and facet detail survive. Boreal 1 supplies a filtered 48 × 27 illumination field. The two approved originals have slightly different registration. Keep their edges separate. The [recipe](masters/boreal.json) controls the light. Dawn is pixel-identical to the original, including after delivery decoding. The source has real 4K pixels but is raster-bound. Do not claim resolution independence for this master.

**Boreal · Pass.** This is the earlier mountain and lake illustration. [Editable Qt paths](source/pass.cpp), deterministic seeds and [five palettes](masters/pass.json) render in a 1920 × 1080 drawing space at 2×. The first proposal’s five 4K JPEGs reproduce byte for byte. The series shares a family and time keys with Crystal. It has its own fixed geometry. Never interpolate between these two environments.

## Offline build

Use a new directory on the authoring workstation. The reference toolchain was GCC 15.3, Qt Gui and Core 6.11.3 including JPEG, pkg-config, libwebp and cwebp 1.6.0, Chromium 158.0.8127.88, Python 3.13, FFmpeg 8.1.3 with x264, Bash and standard file utilities. The browser renders local Canvas paths offline. Encoding versions can change hashes. Review those changes, especially grain and colour, before accepting new baselines.

```sh
studio=$(mktemp -d /tmp/nomos-press.XXXXXX)
source/render "$studio/run" --derive-masks
source/publish "$studio/run"
for record in render.sha256 landmarks.txt uhd.sha256 uhd-landmarks.txt previews.sha256
do
  diff -u "proofs/$record" "$studio/run/proofs/$record" || exit 1
done
```

The first step reproduces the approved continuity review including the historical 1080p Inlet anchors, original films and Pass. Omit --derive-masks for hand-edited masks. The second step creates the new 4K delivery set in scratch without publishing or modifying this checkout. It also exports two full-height review originals under masters and the five full-height Inlet moments. The stored manifests cover 65 outputs. Two runs matched on the reference machine. The [registration test](source/register.cpp) checks 45 Inlet and 65 Crystal samples against each master before delivery compression. All 110 offsets were zero at 4K. Rows named reference compare partner originals separately. Pass is checked against the exact five approved JPEG digests. A digest guards the approved render, independently of the visual registration review needed after geometry edits.

## Delivery choices

| Series | Encoding | Rationale |
|---|---|---|
| Inlet | WebP Q96, sharp chroma conversion | Preserves the narrow cuts and paper. RMS luma difference 1.33–1.39 on a 0–255 scale against the full-resolution render. |
| Crystal | Lossless WebP | Maintains faint branch lines, gradients and the exact Dawn anchor. |
| Pass | Original JPEG Q91 | Avoids a second lossy encode. |

The 15 images total 50,827,867 bytes, down from 105,144,405 bytes for the ten studio PNGs plus five Pass JPEGs. Previews add about 2.3 MiB. The 1024-wide JPEGs let the settings window avoid 4K decoding and a dedicated WebP plugin. A 4K RGBA buffer alone takes 31.6 MiB. Open only the selected print. The [preview tool](source/previews.cpp) checks resolution and pixel differences and prints file bytes, one decode time in milliseconds and RMS luma error. Its timings describe this studio reader only. Measure the actual wallpaper backend and power use on target hardware separately.

## Other displays

The interactive viewer models centred cover. The desktop trial uses the existing wallpaper backend. Choose one protected viewport per series and aspect ratio before authoring additional editions. A monitor change should select one finished export. No live rendering is required.

| Display | Effect and recommended treatment |
|---|---|
| 16∶10 | A 16∶9 cover loses 5% on each side. Inlet already renders at 3840 × 2400 with the full frame. Test the extra vertical space for Pass in the path master. Crystal can use a reviewed horizontal crop. |
| 21∶9 | Cover discards just under 12% above and below. Check the high sun, crystal tips and lake reflection together. Prefer extending shore or sky laterally in the editable masters if those marks are lost. |
| 32∶9 | Cover discards half the image height. Compose wider plates with new lateral space and a fixed centre. Crystal would need an approved extension. |
| 4∶3 and portrait | The 4∶3 crop takes 12.5% off each side, including Inlet trees. Portrait keeps less than a third of the width. Require a separate art-directed frame before offering a dedicated edition. |

Keep circles round. No stretching, mirrored edges or moment-specific recentering. Judge display-specific alternatives independently of the Standard prints.
