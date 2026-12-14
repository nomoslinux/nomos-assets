#!/usr/bin/env python3
"""Rebuild or verify the version 1 artwork index. Studio use only."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]
DELIVERY = Path("atmosphere/delivery")
PHASES = ["dawn", "midday", "golden", "twilight", "midnight"]
SERIES = {"inlet": ("inlet", "Inlet"), "crystal": ("boreal", "Crystal"), "pass": ("boreal", "Pass")}
PRESETS = {"inlet": "inlet", "ebb": "inlet", "boreal": "boreal", "boreal-dawn": "boreal",
           "kiln": "kiln", "kiln-clay": "kiln", "executive-ivory": "executive", "executive-slate": "executive"}
# IDs are catalogue identity. Keep these stable across re-encodes and renames.
PRINTS = {
    "inlet": ["inlet.webp"], "ebb": ["ebb.webp"],
    "boreal": ["Boreal 1.png", "Boreal 2.png"],
    "boreal-dawn": [f"Boreal Dawn {i}.png" for i in range(1, 6)],
    "kiln": ["Kiln 1.jpg", "Kiln 2.png", "Kiln 3.png"],
    "kiln-clay": ["Kiln Clay 1.png", "Kiln Clay 2.png", "Kiln Clay 3.png"],
    "executive-ivory": ["Executive Ivory 1.jpg", "Executive Ivory 2.png"],
    "executive-slate": ["Executive Slate 1.jpg", "Executive Slate 2.png"],
}


def describe(path):
    file = ROOT / path
    w, h = map(int, subprocess.check_output(
        ["magick", "identify", "-ping", "-format", "%w %h", file]).split())
    d = math.gcd(w, h)
    return dict(path=str(path), width=w, height=h, aspectRatio=f"{w//d}:{h//d}",
                sha256=hashlib.sha256(file.read_bytes()).hexdigest())


def catalogue():
    provenance = (ROOT / "PROVENANCE.md").read_text().splitlines()
    records = []
    for slug, files in PRINTS.items():
        for i, filename in enumerate(files, 1):
            path = Path("themes", slug, "backgrounds", filename)
            if not any(f"`{path}`" in row and "**VERIFIED**" in row for row in provenance):
                raise ValueError(f"Missing provenance for {path}")
            records.append(dict(id=f"standard.{slug}.{i}", kind="standard", family=PRESETS[slug],
                                preset=slug, primary=i == 1, series=None, phase=None,
                                provenance="PROVENANCE.md", **describe(path)))
    for series, (family, _) in SERIES.items():
        for phase in PHASES:
            key = f"{series}-{phase}"
            image = describe(DELIVERY / (key + (".jpg" if series == "pass" else ".webp")))
            preview = describe(DELIVERY / "preview" / (key + ".jpg"))
            if (image["width"], image["height"], preview["width"], preview["height"]) != (3840, 2160, 1024, 576):
                raise ValueError(f"Invalid dimensions for {key}")
            records.append(dict(id=f"atmosphere.{family}.{series}.{phase}", kind="atmosphere",
                                family=family, series=series, phase=phase, preview=preview,
                                provenance=f"PROVENANCE.md#{series}", **image))
    return dict(schemaVersion=1, phases=PHASES, presets=PRESETS,
                series=[dict(id=s, family=f, label=label) for s, (f, label) in SERIES.items()],
                standardPreviews={s: describe(DELIVERY / "preview" / (s + ".jpg")) for s in ("inlet", "ebb")},
                artwork=records)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true")
    args = parser.parse_args()
    data = catalogue()
    manifest = ROOT / "artwork.json"
    text = json.dumps(data, indent=2, ensure_ascii=False) + "\n"
    if args.write:
        manifest.write_text(text)
    elif manifest.read_text() != text:
        raise SystemExit("Artwork index differs from the files. Review before regenerating.")
    print(len(data["artwork"]), "prints verified")
