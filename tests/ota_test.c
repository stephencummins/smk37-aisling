/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Host test of firmware/src/ota.c: a fake M-UPGRADE serves a real .fwsc over
 * the SysEx protocol (pack7, cmd 0x30 reads, 0xE0000000 -> "success") and a
 * simulated NOR plays the flash.
 *   cc -o ota_test tests/ota_test.c && ./ota_test FILE.fwsc
 * The SMK-37 Elite's (the board's addresses are in tests/fwsc.h):
 *   cc -DAISLING_BOARD_SMK37=1 -Ifirmware/hal/smk37 -o ota_test tests/ota_test.c && ./ota_test FILE.fwsc
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(AISLING_BOARD_SMK37) && AISLING_BOARD_SMK37
#define FELUCCA_ID "SMK-37 Elite_900"
#else
#define FELUCCA_ID "FM-1_900"
#endif
#define FELUCCA_OTA_DRYRUN 0
#include "fwsc.h"                        /* the package reader, and the board's addresses (T_*) */
#define OTA_FLASH_ID() 0x856014u           /* the firmware's hook: the flash's JEDEC ID read at boot */
static const uint8_t test_uid[8] = {0xD1, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
#define OTA_UNIQUE_ID() test_uid           /* (SESH) and its unique ID */

static uint8_t nor[0x100000];
static uint8_t *logical;
static size_t logical_len;
static uint8_t rx[1024];                 /* one pending host frame (7-bit bytes) */
static uint32_t rx_len, rx_full;
static uint32_t now_ms, requests, ident_replies, mute_after = 0xFFFFFFFFu, bad_erase;
static int committed;
static uint8_t committed_parm[112];
static int32_t last_code;
static uint8_t *corrupt_at;              /* flip a served byte (loader body) */

static uint32_t pack7(const uint8_t *in, uint32_t n, uint8_t *out)
{
    uint32_t acc = 0, nb = 0, o = 0;
    while (n--) {
        acc |= (uint32_t)*in++ << nb;
        nb += 8;
        while (nb >= 7) { out[o++] = acc & 0x7F; acc >>= 7; nb -= 7; }
    }
    if (nb) out[o++] = acc & 0x7F;
    return o;
}

static uint32_t unpack7h(const uint8_t *in, uint32_t n, uint8_t *out)
{
    uint32_t acc = 0, nb = 0, o = 0;
    while (n--) {
        acc |= (uint32_t)*in++ << nb;
        nb += 7;
        if (nb >= 8) { out[o++] = (uint8_t)acc; acc >>= 8; nb -= 8; }
    }
    return o;
}

static void host_reply(const uint8_t *msg, uint32_t n)       /* queue msg as a device-bound frame */
{
    rx_len = pack7(msg, n, rx);
    rx_full = 1;
}

/* ---- hooks ---- */
static int ota_wire_send(const uint8_t *p, uint32_t n)
{
    uint8_t u[64], m[600];
    uint32_t d, addr, len, i, s = 0;
    if (p[0] != 0xF0 || p[n - 1] != 0xF7) { printf("bad wire framing\n"); exit(1); }
    d = unpack7h(p + 1, n - 2, u);
    if (u[2] == 0x11) { ident_replies++; return 0; }
    if (d != 15 || u[2] != 0x30) { printf("unexpected device msg cmd %02x len %u\n", u[2], d); exit(1); }
    addr = u[7] | u[8] << 8 | u[9] << 16 | (uint32_t)u[10] << 24;
    len = u[11] | u[12] << 8 | u[13] << 16;
    if (++requests > mute_after)
        return 0;                                         /* host gone */
    memcpy(m, "\x00\x59\x30", 3);
    m[3] = (uint8_t)(len + 8); m[4] = (uint8_t)((len + 8) >> 8); m[5] = 0;
    m[6] = 0;
    memcpy(m + 7, &addr, 4);
    m[11] = (uint8_t)len; m[12] = (uint8_t)(len >> 8); m[13] = 0;
    if (addr == 0xE0000000u) {
        memset(m + 14, 0, len);
        memcpy(m + 14, "success", 8);
    } else {
        if (addr + len > logical_len) { printf("read past the package %#x\n", addr); exit(1); }
        memcpy(m + 14, logical + addr, len);
        if (corrupt_at && corrupt_at >= logical + addr && corrupt_at < logical + addr + len)
            m[14 + (corrupt_at - (logical + addr))] ^= 0x01;
    }
    for (i = 6; i < 14 + len; i++) s += m[i];
    m[14 + len] = (uint8_t)~s;
    host_reply(m, 15 + len);
    return 0;
}
static int ota_frame_get(const uint8_t **p, uint32_t *n)
{
    if (!rx_full) return 0;
    *p = rx; *n = rx_len;
    return 1;
}
static void ota_frame_done(void) { rx_full = 0; }
static uint32_t ota_now_ms(void) { return now_ms; }
static void ota_idle(void) { now_ms += 1; }
static int ota_erase(uint32_t off)
{
    if (off < T_OTA_LO || off >= T_OTA_HI || (off & 0xFFFu)) { bad_erase++; return -8; }
    memset(nor + off, 0xFF, 4096);
    return 0;
}
static int ota_prog(uint32_t off, const void *src, uint32_t n)
{
    const uint8_t *s = src;
    uint32_t i;
    if (off < T_OTA_LO || off + n > T_OTA_HI) { bad_erase++; return -8; }
    for (i = 0; i < n; i++) nor[off + i] &= s[i];
    return 0;
}
static int ota_fread(uint32_t off, void *dst, uint32_t n) { memcpy(dst, nor + off, n); return 0; }
static void ota_show(uint32_t step, int32_t code) { if (step == 9) last_code = code; }
static void ota_commit(const uint8_t *parm) { committed = 1; memcpy(committed_parm, parm, 112); }

#include "../firmware/hal/fl_map.h"      /* the board's flash map: OTA_AREA, LDR_*, the objects */
#include "../firmware/src/ota.c"

static uint32_t ota_body_off(void)                  /* ota.bin data + 0x20 in the logical image */
{
    uint8_t h[0x400];
    uint32_t i, n;
    memcpy(h, logical, sizeof h);
    ota_jl_enc(h, 0x40);
    n = ota_rd16(h + 8);
    for (i = 0; i < n; i++) {
        uint8_t *e = h + 0x40 + i * 0x50u;
        ota_jl_enc(e, 0x50);
        if (ota_rd16(e) == 100) return ota_rd32(e + 8) + 0x20u;
    }
    return 0;
}

static uint32_t pkg_flash_len(void)                 /* flash.bin's length (file type 0): the board's app area end */
{
    uint8_t h[0x400];
    uint32_t i, n;
    memcpy(h, logical, sizeof h);
    ota_jl_enc(h, 0x40);
    n = ota_rd16(h + 8);
    for (i = 0; i < n; i++) {
        uint8_t *e = h + 0x40 + i * 0x50u;
        ota_jl_enc(e, 0x50);
        if (ota_rd16(e) == 0) return ota_rd32(e + 12);
    }
    return 0;
}

static int check(const char *what, int ok)
{
    printf("%-52s %s\n", what, ok ? "ok" : "FAIL");
    return ok ? 0 : 1;
}

static int area_erased(void)
{
    uint32_t i;
    for (i = T_OTA_LO; i < T_OTA_HI; i++) if (nor[i] != 0xFF) return 0;
    return 1;
}

static void reset_dev(void)
{
    memset(nor, 0xFF, sizeof nor);
    memcpy(nor, logical + 0x400, 0x4000);                 /* device flash head = package flash.bin head */
    rx_full = 0; requests = 0; ident_replies = 0; committed = 0; last_code = 0;
    mute_after = 0xFFFFFFFFu; corrupt_at = NULL; bad_erase = 0;
}

int main(int argc, char **argv)
{
    FILE *f;
    uint8_t *raw;
    size_t n;
    uint32_t blocks;
    int bad = 0, rc;
    char what[64];
    if (argc < 2) { printf("usage: ota_test FILE.fwsc\n"); return 2; }
    f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 2; }
    raw = malloc(0x200000);
    n = fread(raw, 1, 0x200000, f);
    fclose(f);
    logical = malloc(n);
    blocks = fwsc_logical(raw, n, logical, &logical_len);              /* drop the marker bytes */
    if (!blocks) { printf("%s: not a package (no valid header)\n", argv[1]); return 2; }
    printf("  " T_BOARD ": %u marker blocks\n", blocks);
    bad += check("marker blocks as this board's packages have", blocks == T_BLOCKS);
    bad += check("flash.bin as long as this board's app area", pkg_flash_len() == T_APP_HI);

    /* handshake outside a session */
    reset_dev();
    {
        uint8_t m[7] = {0, 0x59, 0x11, 0, 0, 0, 0xFF};
        host_reply(m, 7);
        ota_service();
        bad += check("handshake answered", ident_replies == 1);
        bad += check("identity frame is " FELUCCA_ID,
                     ota_msg[2] == 0x11 && !memcmp(ota_msg + 6, FELUCCA_ID, sizeof FELUCCA_ID - 1));
    }
    {
        /* the plain answer: the text and zeros only (installers that strip only the trailing zeros); the query with
         * the body 01: the same text, zeros, then the flash's JEDEC ID in bytes 24..26 */
        static const uint8_t q1[8] = {0, 0x59, 0x11, 1, 0, 0, 1, 0xFE}, q2[8] = {0, 0x59, 0x11, 1, 0, 0, 2, 0xFD},
                             q3[8] = {0, 0x59, 0x11, 1, 0, 0, 3, 0xFC};
        uint32_t i, z = 1;
        for (i = sizeof FELUCCA_ID - 1u; i < 27u; i++) z &= ota_msg[6 + i] == 0;
        bad += check("plain answer: zeros after the text, no chip ID", z);
        host_reply(q1, 8);
        ota_service();
        z = 1;
        for (i = sizeof FELUCCA_ID - 1u; i < 24u; i++) z &= ota_msg[6 + i] == 0;
        bad += check("body 01: answered, the same text, zeros between",
                     ident_replies == 2 && ota_msg[2] == 0x11 && ota_rd24(ota_msg + 3) == 27u &&
                     !memcmp(ota_msg + 6, FELUCCA_ID, sizeof FELUCCA_ID - 1) && z);
        bad += check("body 01: the JEDEC ID in bytes 24..26, big-endian",
                     ota_msg[30] == 0x85 && ota_msg[31] == 0x60 && ota_msg[32] == 0x14);
        host_reply(q2, 8);                   /* (SESH) 02: the text, the JEDEC ID, the unique ID; 42 bytes, so not
                                              * the installer's 34 */
        ota_service();
        z = 1;
        for (i = sizeof FELUCCA_ID - 1u; i < 24u; i++) z &= ota_msg[6 + i] == 0;
        bad += check("body 02: answered, 35 bytes: the same text, zeros between",
                     ident_replies == 3 && ota_msg[2] == 0x11 && ota_rd24(ota_msg + 3) == 35u &&
                     !memcmp(ota_msg + 6, FELUCCA_ID, sizeof FELUCCA_ID - 1) && z);
        bad += check("body 02: the JEDEC ID in bytes 24..26, the unique ID in 27..34",
                     ota_msg[30] == 0x85 && ota_msg[31] == 0x60 && ota_msg[32] == 0x14 &&
                     !memcmp(ota_msg + 33, test_uid, 8));
        {                                    /* on the wire: F0, 48 bytes, F7, and its checksum good */
            uint8_t u[64];
            uint32_t s = 0, k;
            const uint32_t d = unpack7h(ota_wire + 1, 48, u);
            for (k = 6; k < 41; k++) s += u[k];
            bad += check("body 02: 50 bytes on the wire, 42 unpacked, its checksum",
                         ota_wire[0] == 0xF0 && ota_wire[49] == 0xF7 && d == 42 && u[41] == (uint8_t)~s &&
                         !memcmp(u, "\x00\x59\x11\x23\x00\x00", 6));
        }
        host_reply(q3, 8);
        ota_service();
        bad += check("another one-byte body: not answered", ident_replies == 3);
    }

    /* full session */
    reset_dev();
    rc = ota_session();
    printf("  %u requests\n", requests);
    bad += check("session commits", rc == 0 && committed);
    bad += check("headers + loader + confirm, no head reads", requests >= 10 && requests <= 30);
    {
        uint8_t *h = nor + T_OTA_LO, *p = committed_parm;
        bad += check("staged body == the package's loader", !memcmp(nor + T_OTA_LO + 0x20, logical + ota_body_off(), 64));
        bad += check("LOADER.BIN head CRC",
                     (h[0] | h[1] << 8) == ota_crc16(h + 2, 30, 0) && !memcmp(h + 16, "LOADER.BIN", 10));
        snprintf(what, sizeof what, "record at %#x == RAM record", T_RES);
        bad += check(what, !memcmp(nor + T_RES, p, 112));
        bad += check("record CRC / type / magic / ota_addr",
                     (p[0] | p[1] << 8) == ota_crc16(p + 2, 78, 0) && (p[2] | p[3] << 8) == 0x5A0D &&
                     (p[6] | p[7] << 8) == 0x5441 && ota_rd32(p + 72) == T_OTA_LO);
        snprintf(what, sizeof what, "nothing written outside %#x..%#x", T_OTA_LO, T_OTA_HI - 1);
        bad += check(what, bad_erase == 0);
    }
    /* boot cleanup erases it */
    bad += check("boot cleanup erases the area", ota_boot_cleanup() == 1 && area_erased());
    bad += check("second boot: nothing to do", ota_boot_cleanup() == 0);

    /* host disappears in the middle */
    reset_dev();
    mute_after = 4;
    rc = ota_session();
    bad += check("host gone -> no commit, area clean", rc < 0 && !committed && area_erased());

    /* host never confirms */
    reset_dev();
    mute_after = 0xFFFFFFFFu;
    {
        uint32_t total;
        rc = ota_session();
        total = requests;                                  /* requests of a full run incl. confirm */
        reset_dev();
        mute_after = total - 1;                            /* answer everything but the confirmation */
        rc = ota_session();
        bad += check("no 'success' -> -13, no commit, area clean", rc == -13 && !committed && area_erased());
    }

    printf("%s\n", bad ? "OTA TEST FAILED" : "ota test passed");
    return bad != 0;
}
