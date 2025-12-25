# koyoh_kgd_con

MSP430FR5969 firmware for the **KGD CON MCU** (controller side) used in the KOYOH mission instrument chain.

## What this firmware does (high level)

- Interfaces to **OBC** over UART (HOST_IF): receives commands and sends housekeeping / telemetry packets.
- Interfaces to **FE MCU** over UART: periodically receives **64 ms light-curve counts (3 energy bands)**.
- Generates 1024 ms light-curves from 64 ms bins, estimates background over ~16 s, and performs **Poisson-based trigger detection** (implemented in a squared domain to avoid `sqrt()`).
- After a trigger, commands the FE MCU to **freeze** its ring buffers and to **transfer burst data** to the CON side (FE is responsible for burst-data generation and windowing).

> Note: The detailed burst-data timing windows (8/64/1024 ms light-curves and ~1 s spectra) are implemented on the FE side. The CON side mainly decides *when* to freeze and *what* to request/forward.

## Build

This repository is structured as a CCS (Code Composer Studio) project.

Typical workflow:
1. Open the project in CCS.
2. Select the target configuration under `targetConfigs/` (MSP430FR5969).
3. Build (Debug/Release).

### Generated artifacts

`Debug/` and other build outputs are intentionally **not** tracked in this public repository.

## License

- **MIT License** applies to the original source code in this repository **unless stated otherwise** (see `LICENSE`).
- `lnk_msp430fr5969.cmd` is provided under a **Texas Instruments BSD-3-Clause-like license notice**, preserved in that file.
  A copy of the notice is included in `LICENSES/TI_BSD3.txt`.

In short: the repository is *multi-licensed* on a per-file basis, which is compatible with MIT distribution.
