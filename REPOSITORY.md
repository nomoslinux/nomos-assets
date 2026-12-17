# Repository contract

The authoritative statement of what this repository is for. Read it before
working here.

## Purpose

The public distribution repository for finished, approved NomOS artwork.

## Ownership

The NomOS maintainer approves every asset. Artwork is prepared elsewhere and
arrives here finished.

## Belongs here

- Finished approved artwork and the previews the desktop needs.
- `artwork.json`, the runtime catalogue. Every asset is listed in it with
  its digest.
- `LICENSE` and `PROVENANCE.md`. Every image has a provenance entry before
  it is added.
- Packaging (`flake.nix`, `flake.lock`), the distribution check, and the
  short documents `README.md` and `REPOSITORY.md`.

## Does not belong here

This is a distribution repository, not a development space. On every
branch, pull request, description and attachment, keep out:

- masters, source files, rendering programs and recipes;
- studies, drafts, alternatives, comparisons, galleries and films;
- review, verification and reproducibility records;
- any file that is not in the catalogue or named above;
- any asset whose redistribution basis is not recorded.

A later deletion does not remove a file from history. Check every outgoing
commit, not only the last one.

## Dependencies

nixpkgs only, for packaging. Nothing here may depend on a renderer, a
studio tool or another repository. Consumers pin an exact commit and read
only the `standard`, `atmosphere`, `applications` and `manifest` packages or
`themes/<slug>/backgrounds/`.

## Canonical for

The distributed bytes of official NomOS artwork, their catalogue
(`artwork.json`) and their provenance record.

## Publication

Everything pushed here is public immediately and permanently. Push only
the finished tree. The `distribution` check rejects any commit containing a
file outside the catalogue and the named documents; it runs after a push,
so it is a safety net and not the gate.

## Releases

A merge to `main` is a release. Released assets are immutable: a published
path keeps its bytes. Artwork is upgraded deliberately, as a new catalogue
revision with its own digests and provenance, and reaches a consumer only
when that consumer moves its pin.
