---
title: "Changelog"
description: "Project changelog following Keep a Changelog conventions."
---

Follows [Keep a Changelog](https://keepachangelog.com/en/1.0.0/). Use semantic versioning.

## [Unreleased]

### Added

- D19 (B340A) in front of the 5 V buck. Before, USB put about 4 V on the 12 V bus when the 12 V was
  off, and with JP1 on 2-3 a 12 V relay or valve on an output could stay held.
- A bench test sketch in `firmware/`, for steps 9 to 14 of the [power-up page](testing.md).

### Changed

- D13 to D16 are bidirectional (SMF33CA instead of SMF33A). Before, a load wired in reverse ran all
  the time, and the e-stop could not stop it.

## [v0.0.0] – 2025-XX-YY

### Added

- Initial board schematic and layout
