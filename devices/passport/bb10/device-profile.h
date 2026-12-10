/* SPDX-License-Identifier: Apache-2.0 */
/* Copyright The bb2droid Authors */
/*
 * device-profile.h — PER-DEVICE PROFILE of the BB10-side tools (C side).
 *
 *   Device:    BlackBerry Passport (Windermere), SQW100-4, MSM8974AA
 *   Firmware:  BB10 10.3.3.3216 (platform 10.3.3.2049, kernel QNX 8.0.0 build 2018/02/21)
 *
 * Physical addresses that are true for this phone and this firmware only. The tools under bb10/
 * include this file through -I devices/$DEVICE/bb10 (DEVICE defaults to classic). The same
 * values for the Python tools are in payload-policy.py next to this file; make-payload.py's
 * self-test compares the two. Another phone or firmware needs its own copy of both files with
 * its own values (devices/_template/bb10 has empty skeletons). Do not copy these values to a
 * different device: every one of them decides where a tool reads or where the handoff writes.
 *
 * Where the values come from: `pidin syspage=asinfo` as root on the phone (SSH over USB,
 * firmware 10.3.3.3216 after AutoRoot v4), confirmed against the upstream Linux device tree
 * arch/arm/boot/dts/qcom/qcom-msm8974.dtsi (watchdog, timer, GIC addresses).
 *
 * RAM layout (two banks, MSM8974):
 *   0x00000000–0x5FFFFFFF  1.5 GiB  (low bank; first ~20 MiB reserved for firmware/boot)
 *   0x80000000–0xDFFFFFFF  1.5 GiB  (high bank; entirely sysram)
 *
 * Preserved memory: 0x0000D000, size 0x00E00000 (14 MiB).
 * Ring buffer halves: 0x00005000 and 0x00009000, each 0x4000 (16 KiB).
 */
#ifndef BB2DROID_DEVICE_PROFILE_H
#define BB2DROID_DEVICE_PROFILE_H

/* The RAM window a handoff blob states in its header (payload-policy.py RAM_LO, RAM_LAST): the
 * loader refuses a blob with another one. Both banks: 0x00000000 up to the end of the high bank. */
#define DEV_RAM_LO   0x00000000u
#define DEV_RAM_LAST 0xDFFFFFFFu

/* TrustZone RAM (asinfo "tz_non_reloc"). A non-secure read of it may raise an external abort. */
#define DEV_TZ_RAM_FIRST 0x0FC00000u
#define DEV_TZ_RAM_LAST  0x0FD5FFFFu

/* APCS watchdog block (qcom,apss-wdt-msm8974 in the upstream DTS, compatible qcom,kpss-wdt).
 * On MSM8974 the KPSS timer/watchdog moved from the MSM8960 address to 0xF9017000. */
#define DEV_KPSS_BASE 0xF9017000u

/* The preserved-memory region the stock startup reserves, and the tail of it that the stock
 * software leaves unused (where the trace object and the park page are reserved).
 * From pidin syspage=asinfo: preservedmem 0x0000D000–0x00E0CFFF. */
#define DEV_PMEM_BASE       0x0000D000u
#define DEV_PMEM_SIZE       0x00E00000u
/* TODO: measure the actual unused tail on this firmware. These are conservative estimates
 * (the last 1 MiB of preservedmem), to be tightened after a pmem-object dump. */
#define DEV_PMEM_TAIL_FIRST 0x00D0D000u
#define DEV_PMEM_TAIL_LAST  0x00E0CFFFu

/* Lowest physical address the handoff blob may be placed at.
 * End of the firmware/boot reserved area (unified_fw_memory ends at 0x0F9FFFFF,
 * modem_shared_efs ends at 0x0FEFFFFF) + 1, rounded up. */
#define DEV_BLOB_FLOOR 0x0FF00000u

/* The four address ranges (inclusive first, last) a handoff blob must never write:
 *   0: not RAM: gap between the two banks (0x60000000–0x7FFFFFFF)
 *   1: firmware, vectors, reset_info (0x00000000–0x00004FFF)
 *   2: preservedmem body below the free tail (0x0000D000–0x00D0CFFF)
 *   3: above preservedmem: modem, efs, MMIO, inter-bank gap (0x00E0D000–0xFFFFFFFF)
 *
 * Note: on MSM8974 the ring halves (0x5000–0xCFFF) and the preservedmem tail (0xD0D000–0xE0CFFF)
 * lie inside the firmware area. The deny ranges leave a hole at 0x5000–0xCFFF for the ring and
 * at 0xD0D000–0xE0CFFF for the trace. The ring target check validates them separately. */
#define DEV_HARD_DENY                                                                              \
    { 0x60000000u, 0x7FFFFFFFu, 0x00000000u, 0x00004FFFu, 0x0000D000u, 0x00D0CFFFu, 0xE0000000u,  \
      0xFFFFFFFFu }

/* QNX system RAM below the Linux memory banks: where the SCM buffer of the stock TrustZone
 * manager can be (its address differs from boot to boot).
 * From pidin syspage=asinfo: sysram ranges in the low bank that are below the Linux banks. */
#define DEV_SCM_WINDOWS                                                                            \
    { { 0x01400000u, 0x059B4FFFu }, { 0x0FF00000u, 0x100C5E1Fu }, { 0x00000000u, 0x00000000u } }

#endif
