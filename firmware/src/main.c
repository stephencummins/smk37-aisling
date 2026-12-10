/* SPDX-License-Identifier: GPL-3.0-only */
/* AMB-1 firmware for the M-VAVE FM-1: one compilation unit for the platform and the app
 * (Felucca's layout, as X0X: the HAL is header-only, so everything that touches it is here).
 * The instrument (dsp/amb.c) is a separate unit compiled at -O2 by tools/build.py; this one is
 * -Os. Order matters. */
#include <stdint.h>
#include "board_caps.h"           /* AISLING_BOARD_SMK37 and what the board has (CAP_*) */
#include "fm1_time.h"
#include "fm1_sys.h"
#include "fm1_irq.h"
#include "fm1_guard.h"
#if AISLING_BOARD_SMK37
#include "smk37/smk_input.h"      /* the SMK's matrix behind fm1_input.h's interface */
#else
#include "fm1_input.h"
#endif
#include "fm1_timer.h"
#include "fm1_audio.h"
#if AISLING_BOARD_SMK37
#include "smk37/smk_adc.h"        /* the battery, on an analog mux (the SMK's MASTER is an encoder) */
#include "smk37/smk_lcd_hw.h"     /* fm1_lcd_hw.h's interface on the SMK's pins */
#include "smk37/smk_rgb.h"        /* the pads' lights, on the screen's SPI1 */
#ifndef LCD_BAUD
#define LCD_BAUD 4u               /* 12 MHz, the stock's, until it is tried faster on the device */
#endif
#else
#include "fm1_adc.h"
#include "fm1_lcd_hw.h"
#endif
#include "fm1_flash.h"
#include "fm1_xip.h"
#include "fm1_perf.h"

#include "libc.c"
#include "lcd.c"
#include "gfx.c"

static volatile uint32_t fm1_ms;  /* milliseconds since boot (TIMER4-based, TIMER5 ISR) */
#define RING_PUBLISH() __asm__ volatile("" ::: "memory")
static inline int32_t clamp(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

#include "app/plat.h"

#define FELUCCA_OTA 1             /* M-UPGRADE update entry: keeps the web installer working */
#ifndef EN_CDC
#define EN_CDC 0                  /* USB serial console off: one plain MIDI interface */
#endif
#define FELUCCA_CDC EN_CDC
#ifndef EN_UAC
#define EN_UAC 1                  /* USB audio input: the master output, recordable over the cable */
#endif
#define FELUCCA_UAC EN_UAC
#ifndef FELUCCA_ID
#define FELUCCA_ID "FM-1_700"     /* package identity (tools/build.py) */
#endif
#include "usb.c"
#ifndef EN_TRS
#if AISLING_BOARD_SMK37
#define EN_TRS 0                  /* none: its PH8 is a matrix row */
#else
#define EN_TRS 1                  /* MIDI IN on the TRS jack */
#endif
#endif
#if EN_TRS && AISLING_BOARD_SMK37
#error "EN_TRS: the SMK-37 Elite has no TRS MIDI IN (PH8, the FM-1's UART RX, is one of its matrix rows)"
#endif
#if EN_TRS
#include "midi_uart.c"
#endif

static uint8_t flash_ok;          /* JEDEC id matched at boot */
static uint32_t flash_jedec;      /* the JEDEC id read at boot, for the identity reply (ota.c) */
static uint8_t flash_uid[8];      /* (SESH) the flash's unique ID, read at boot (fl_uid_ram), folded to 8 bytes: so two
                                   * FM-1s on one build tell apart (ota.c's query 02). All 0: not read */
/* (SESH) the flash's unique ID: Read Unique ID (4B), four dummy bytes (on the Puya P25Q80 three address bytes 0 and a
 * dummy, the same thing), then 128 bits, read here as 16 bytes and folded to 8 (the halves XORed: unique if either
 * half is). Both the FM-1's flashes (FL_JEDEC_OK) have it. IRQs off, out in RAM; here, not in fm1_flash.h, so the
 * update loader (which includes that) doesn't carry it */
static RAMFN void fl_uid_ram(uint8_t *out)
{
    fl_saved_t s;
    uint8_t b[16];
    uint32_t i;
    if (fl_enter(&s))
        return;
    fl_cs(0);
    fl_tx(0x4B);
    fl_tx(0); fl_tx(0); fl_tx(0); fl_tx(0);
    for (i = 0; i < 16u; i++)
        b[i] = fl_rx();
    fl_cs(1);
    fl_exit(&s);
    for (i = 0; i < 8u; i++)
        out[i] = (uint8_t)(b[i] ^ b[i + 8u]);
}
static void audio_silence(void);
static int st_read(uint32_t off, void *dst, uint32_t n)   /* 256-byte IRQ-off windows: audio keeps up */
{
    uint8_t *d = dst;
    while (n) {
        uint32_t k = n > 256u ? 256u : n, f = irq_save();
        int rc = FL_FAR(fl_read_ram)(off, d, k);
        irq_restore(f);
        if (rc)
            return rc;
        off += k;
        d += k;
        n -= k;
    }
    return 0;
}
static int st_erase(uint32_t off)
{
    uint32_t took;
    if (!FL_STORE_OK(off, 0x1000u))
        return -8;
    audio_silence();
    return fl_erase4k(off, &took);
}
static int st_prog(uint32_t off, const void *src, uint32_t n)
{
    if (!FL_STORE_OK(off, n))
        return -8;
    return fl_write(off, src, n);
}
#include "storage.c"

struct bootguard_s { uint32_t magic, failed, pending; };
extern struct bootguard_s bootguard;
#define OTA_FLASH_ID() flash_jedec
#define OTA_UNIQUE_ID() flash_uid
#include "ota.c"
static uint32_t ota_now_ms(void) { return fm1_ms; }
static void ota_idle(void) { fm1_wdt_feed(); }
static int ota_in_area(uint32_t off, uint32_t n) { return FL_IN(off, n, OTA_AREA, OTA_AREA + OTA_AREA_LEN); }
static int ota_erase(uint32_t off)
{
    uint32_t took;
    if (!ota_in_area(off, 0x1000u) || (off & 0xFFFu))
        return -8;
    audio_silence();
    return fl_erase4k(off, &took);
}
static int ota_prog(uint32_t off, const void *p, uint32_t n)
{
    if (!ota_in_area(off, n))
        return -8;
    return fl_write(off, p, n);
}
static int ota_fread(uint32_t off, void *p, uint32_t n) { return st_read(off, p, n); }
static void ota_show(uint32_t step, int32_t code)
{
    static const char *const STEP[] = {"", "PACKAGE", "CHECK HEAD", "LOADER", "CONFIRM", "RESTART"};
    lcd_fill(0, 0, 240, 240, C_BLACK);
    draw_text_box(0, 92, 240, &FONT_S, "UPDATE", C_WHITE, 1);
    if (step < 9u) {
        draw_text_box(0, 124, 240, &FONT_S, STEP[step < 6u ? step : 0], C_HI, 1);
        return;
    }
    draw_text_box(0, 124, 240, &FONT_S, code == 1 ? "DRY RUN OK" : "FAILED", C_HI, 1);
    fm1_delay_ms(1500);
}
static void ota_commit(const uint8_t *parm)
{
    bootguard.pending = 0;                              /* intentional reset */
    bootguard.failed = 0;                               /* a new install starts with a clean slate */
    usb_detach();
    fm1_delay_ms(30);
    fm1_enter_update(parm);
}

#include "app/app.h"
#define ANN_NAME "AISLING " EN_VERSION
#include "ann_words.h"            /* the link to AMB-1's words file (tools/gen_words.py, from firmware/words.tsv) */
#include "announce.c"             /* the screen as text for a screen reader (fm1-reader) */
static int ann_wire_send(const uint8_t *p, uint32_t n)   /* never waits: no room (nobody reading), not sent */
{
    if (!usb.config || usb.suspended || SXQ - (so_w - so_r) < (n + 2u) / 3u)
        return -1;
    return ota_wire_send(p, n);
}
static int link_wire_send(const uint8_t *p, uint32_t n) { return ann_wire_send(p, n); }   /* the USB link's (app/link.c) */
/* (RUN4 CTL, app/run4.c) a whole frame or nothing, never waiting: 1 sent. A note (one USB-MIDI packet) goes in the
 * SysEx ring too, behind any frame: the main loop is that ring's only writer (the notes' ring is the audio ISR's) */
static int run4_wire_send(const uint8_t *p, uint32_t n) { return ann_wire_send(p, n) == 0; }
static int run4_usb_up(void) { return usb.config && !usb.suspended; }
static int run4_pkt_send(uint32_t pkt)
{
    if (!run4_usb_up() || so_w - so_r >= SXQ)
        return 0;
    sx_out_q[so_w % SXQ] = pkt;
    RING_PUBLISH();
    so_w++;
    return 1;
}
static int run4_frame_take(const uint8_t **p, uint32_t *n) { return ota_frame_get(p, n); }
static void run4_frame_done(void) { ota_frame_done(); }
#include "app/panel.c"
#include "app/plat_fm1.c"
#include "app/project.c"
#include "app/ui.c"
#include "app/main_fm1.c"
