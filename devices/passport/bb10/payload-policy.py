# SPDX-License-Identifier: Apache-2.0
# Copyright The bb2droid Authors
"""PER-DEVICE PROFILE of the BB10-side tools (Python side).

  Device:    BlackBerry Passport (Windermere), SQW100-4, MSM8974AA
  Firmware:  BB10 10.3.3.3216 (platform 10.3.3.2049, kernel QNX 8.0.0 build 2018/02/21)

The memory policy bb10/payload/make-payload.py applies to every blob it builds: which physical
addresses a blob may never write, where the trace object must lie, and which RAM the Linux
kernel is given. make-payload.py loads this file from devices/$DEVICE/bb10 (DEVICE defaults to
classic). The C tools take the same values from device-profile.h next to this file, and
make-payload.py's self-test compares the two.

Where the values come from: `pidin syspage=asinfo` as root on the phone (SSH over USB,
firmware 10.3.3.3216 after AutoRoot v4), confirmed against the upstream Linux device tree
arch/arm/boot/dts/qcom/qcom-msm8974.dtsi (watchdog, timer, GIC addresses).

RAM layout (two banks, MSM8974):
  0x00000000–0x5FFFFFFF  1.5 GiB  (low bank; first ~20 MiB reserved for firmware/boot)
  0x80000000–0xDFFFFFFF  1.5 GiB  (high bank; entirely sysram)
"""
RAM_LO, RAM_LAST = 0x00000000, 0xDFFFFFFF
# (first, last, what is there): ranges a blob must never write. The loader checks the same four.
# Note: on MSM8974 the preservedmem tail (0x00D0D000..0x00E0CFFF) and the ring halves
# (0x00005000..0x0000CFFF) lie inside the firmware area. The deny ranges are arranged so
# the tail is accessible but the ring halves are not denied (they are inside preservedmem,
# and the ring target check verifies them separately).
HARD_DENY = [
    (0x60000000, 0x7FFFFFFF, "not RAM: gap between the two banks"),
    (0x00000000, 0x00004FFF, "firmware, vectors, reset_info"),
    (0x0000D000, 0x00D0CFFF, "preservedmem body below the free tail (stock objects, TOC)"),
    (0xE0000000, 0xFFFFFFFF, "not RAM: MMIO space (GIC, watchdog, TLMM, GCC, SPMI, MDSS)"),
]
# Preserved-memory region (pidin syspage=asinfo: preservedmem 0x0000D000–0x00E0CFFF, 14 MiB).
# TODO: measure the actual unused tail on this firmware via pmem-object. These are conservative.
PMEM_TAIL = (0x00D0D000, 0x00E0CFFF)
# Stock log ring halves (pidin syspage=asinfo: ringbuffer 0x5000–0x8FFF, inactive 0x9000–0xCFFF).
RING_HALVES = (0x00005000, 0x00009000)
RING_LEN = 0x4000
# QNX system RAM below the Linux banks: where the stock SCM buffer can be.
# From pidin syspage=asinfo: sysram ranges in the low bank below the Linux banks.
SCM_WINDOWS = [(0x01400000, 0x059B4FFF), (0x0FF00000, 0x100C5E1F)]
SCM_DENY = 2    # index in HARD_DENY that covers the region the SCM windows are carved from
BLOB_FLOOR = 0x0FF00000  # lowest address the blob may be placed at (matches DEV_BLOB_FLOOR)
KPSS_BASE = 0xF9017000   # watchdog block (MSM8974 kpss layout)
KPSS_FLAGS = 0x100        # F_WDT_KPSS_LAYOUT: compact watchdog register offsets
# The two memory banks given to the Linux kernel (ATAG_MEM).
# Low bank: after the QNX image (IFS ends at 0x118501FF), leave margin, start at 0x12000000.
# High bank: the entire second bank.
LINUX_BANKS = [(0x12000000, 0x5FFFFFFF), (0x80000000, 0xDFFFFFFF)]
