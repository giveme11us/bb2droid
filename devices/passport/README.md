<!-- SPDX-License-Identifier: Apache-2.0 -->
<!-- Copyright The bb2droid Authors -->

# BlackBerry Passport (Windermere)

Device profile for the BlackBerry Passport, SQW100-4, MSM8974AA (Snapdragon 800/801).

## Hardware

| Item | Value |
|---|---|
| SoC | Qualcomm MSM8974AA (Snapdragon 800/801), 4× Krait 2265 MHz, ARMv7 |
| RAM | 3 GiB in two banks: 0x00000000–0x5FFFFFFF (1.5 GiB) + 0x80000000–0xDFFFFFFF (1.5 GiB) |
| Storage | eMMC ~30 GiB; microSD slot |
| Display | 1440×1440, 24-bit, MDSS controller at 0xFD900000 |
| PMIC | PM8941 (SPMI at 0xFC4CF000) |
| Wi-Fi + Bluetooth | Broadcom BCM4339 (same as Nexus 5; Linux driver: brcmfmac) |
| GPU | Adreno 330 (Linux driver: freedreno) |
| Keyboard | Physical QWERTY with capacitive touch surface (trackpad gestures) |
| Board codename | Windermere (4ROW variant, rev 05) |

## Firmware

Tested with BB10 10.3.3.3216 (platform version 10.3.3.2049, QNX kernel 8.0.0 build
2018/02/21), rooted with AutoRoot v4.

## Key differences from the Classic (MSM8960)

- **Two RAM banks** instead of one: 0x00–0x5F and 0x80–0xDF, with a gap at 0x60–0x7F.
- **MMIO above RAM** at 0xF9000000+, not below 0x80000000.
- **Watchdog** at 0xF9017000 (compatible `qcom,kpss-wdt`), not 0x0208A000.
- **Shared IMEM** at 0xFE805000, not 0x2A03F000.
- **TrustZone** at 0x0FC00000, not 0x8F700000.
- **Preserved memory** at 0x0000D000 (14 MiB), not 0xBF1F7000.
- **Ring buffer** at 0x00005000/0x00009000 (8 KiB halves), not 0xBFFF7000/0xBFFFB000.

## Status

- [x] Root access (AutoRoot v4, SSH as root over USB)
- [x] Memory map from `pidin syspage=asinfo`
- [x] Device profile (`device-profile.h`, `payload-policy.py`)
- [ ] TrustZone watchdog analysis (`tzwdt-firmware-profile.h`)
- [ ] Preserved-memory tail measurement (pmem-object dump)
- [ ] Payload adapted for MSM8974
- [ ] First boot of a Linux kernel
