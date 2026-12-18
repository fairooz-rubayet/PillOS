# PillOS Brand Guide (v1)

## Identity
PillOS uses an original red-capsule mark inspired by the *feeling* of retro-futuristic / industrial cyberpunk capsule iconography (rebellious, technical, minimal). **It is not the AKIRA logo and does not copy/trace AKIRA artwork, lettering, or composition.**

## Logo assets (`assets/logo/`)
- `pillos-logo.svg` — primary logo (capsule mark + `PILL OS` wordmark)
- `pillos-mark.svg` — standalone capsule mark (icon/avatar/favicon source)
- `pillos-mark-mono.svg` — monochrome mark
- `social-preview.svg` — social/OG preview card
- `logo.svg`, `logo-mark.svg`, `favicon.svg` — hub legacy assets (kept)

## Color
- Background / black: `#0A0A0A`
- Panel / graphite: `#131313` / `#161616`
- Capsule red (primary): `#D82020`
- Text (warm off-white): `#F2EDE6`
- Muted: `#A8A29C`
- Line/grid: `#2A2A2A`

## Typography
- UI/wordmark feel: bold geometric sans (Space Grotesk / Arial Black fallback in SVG)
- Technical labels/code: IBM Plex Mono / monospace

## Usage
- Prefer red-on-dark or off-white-on-dark. Use monochrome for single-color contexts.
- Keep clear space around the mark (at least the capsule corner radius).
- Minimum size: mark should remain legible at 24px (favicon) — the circuit trace is simplified for this.
- Use SVG as source of truth.

## Don't
- Do not recolor the capsule to arbitrary gradients.
- Do not stretch or skew.
- Do not place on low-contrast red backgrounds.
- Do not recreate or substitute the AKIRA capsule.

## Exports
SVGs are provided. PNG/favicon raster exports can be generated from SVG (e.g. Inkscape/`rsvg-convert`) when needed; no raster binaries were fabricated in this migration.
