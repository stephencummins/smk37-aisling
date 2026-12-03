/* SPDX-License-Identifier: GPL-3.0-only */
/* (RUN4 CTL) the FM-1 as a controller of RUN4 (Eugen Schott's iPad app, 1.9 on), through his RUN4 CTL SDK 0.2.1
 * (firmware/src/run4ctl, MIT). Part of ui.c, after link.c; not in the web builds (the emulator and the editor).
 *
 *   OCT- + OCT+    tapped together (both down, then both up within RUN4_TAP, nothing else held): RUN4's controller;
 *                  the same again: back to AISLING. Held 5 s it is still the update mode (main_fm1.c)
 *
 * In RUN4's mode the buttons, the seven knobs and MASTER go to RUN4 (the SDK's frames, F0 7D 52 34 .. F7), the keys
 * as notes on channel 1 (F3 = 53, the protocol's), and the screen and the lights show what RUN4 sends: its page, the
 * four knobs' tiles, its lights, its tempo and bar, a message, a list. AISLING goes on playing meanwhile (its own
 * MASTER as well: the knob is the knob) and saves as it always does; nothing of it is changed by RUN4.
 * OCT- and OCT+ go to RUN4 a moment late (RUN4_OCT_WAIT, or as a tap on letting go), so the pair is never sent.
 *
 * Nothing goes out before the first time RUN4's mode is chosen: from then on, while USB is up, the SDK says HELLO
 * once a second until RUN4 answers (in AISLING's mode as "local", so RUN4 leaves the screen alone).
 * The SDK's calls are made only from the main loop (ui_frame, ui_input_only, run4_pump), never from an ISR. */
#include "../run4ctl/run4ctl.h"

#define RUN4_TAP 1500u                   /* ms: the pair let go within this, a tap */
#define RUN4_OCT_WAIT 250u               /* ms: OCT- or OCT+ held alone this long goes to RUN4 as held */
#define RUN4_BIG_MS 1200u                /* ms: the big value view after the last VALUE for it */
#define RUN4_TURN_MS 1500u               /* ms: a VALUE this soon after its knob's turn shows big */
#define RUN4_QN 32u                      /* button and key changes waiting for room (the protocol's 32) */
#define RUN4_KEY0 32u                    /* (a queue id: buttons 0..13, keys RUN4_KEY0 + 0..26) */
#define RUN4_NOTE0 53u                   /* key 0, F3 */
#define RUN4_VEL 100u                    /* (AISLING reads no velocity) */
#define RUN4_OCTS (1u << B_OCTDN | 1u << B_OCTUP)

static struct {
    r4ctl_t c;
    uint8_t ok, on, opted, link, connected, have_page, dirty;
    uint8_t both;                        /* OCT- and OCT+ were down together, since both_t */
    uint32_t both_t;
    uint32_t oct_t[2];                   /* OCT- / OCT+ down alone, not sent yet: since (0: not waiting) */
    uint32_t scan_btn, scan_keys;        /* the changes taken from the panel (queued) */
    uint32_t sent_btn, keys_on;          /* what RUN4 has: buttons down, keys sounding */
    uint8_t q[RUN4_QN], qr, qw;          /* id | 0x80 down */
    int32_t acc[NE];                     /* detents not sent yet */
    uint32_t turn_t[4];                  /* K1..K4: last turned */
    int8_t big;                          /* the slot shown big, -1 none */
    uint32_t big_until, toast_until, drawn_t;
    uint8_t led_b[R4P_NBTN], led_k[R4P_NKEY];
    r4p_page_t page;
    r4p_status_t st;
    r4p_list_t list;                     /* total 0: closed */
    char toast[R4P_STR_MAX + 1];
    char said[R4P_STR_MAX + 1];          /* the page title last said to a screen reader */
} r4;

/* ---------------------------------------------------------------- the SDK's callbacks --- */
static int r4_send_sysex(void *u, const uint8_t *f, size_t n) { (void)u; return run4_wire_send(f, (uint32_t)n); }
static int r4_send_midi(void *u, const uint8_t *m, size_t n)   /* one message: one USB-MIDI packet, cable 0 */
{
    uint32_t pkt;
    (void)u;
    if (!n || n > 3u)
        return 0;
    pkt = (m[0] >= 0xF0u ? 0xFu : (uint32_t)m[0] >> 4) | (uint32_t)m[0] << 8;
    if (n > 1u)
        pkt |= (uint32_t)m[1] << 16;
    if (n > 2u)
        pkt |= (uint32_t)m[2] << 24;
    return run4_pkt_send(pkt);
}
static void r4_message(void *u, const r4p_msg_t *m)
{
    (void)u;
    switch (m->cmd) {
    case R4P_HELLO_ACK:
        r4.have_page = 0;
        r4.list.total = 0;
        r4.big = -1;
        break;
    case R4P_PAGE:
        r4.page = m->u.page;
        r4.have_page = 1;
        r4.big = -1;
        break;
    case R4P_VALUE: {
        const r4p_value_t *v = &m->u.value;
        if (v->slot < R4P_NSLOTS) {
            const uint32_t now = plat_ms();
            r4.page.slot[v->slot].value = v->value;
            memcpy(r4.page.slot[v->slot].text, v->text, sizeof v->text);
            if ((v->flags & R4P_VF_BIG) || now - r4.turn_t[v->slot] < RUN4_TURN_MS) {
                r4.big = (int8_t)v->slot;
                r4.big_until = now + RUN4_BIG_MS;
            } else if (r4.big == (int8_t)v->slot) {
                r4.big_until = now + RUN4_BIG_MS;
            }
        }
        break;
    }
    case R4P_LEDS:
        memcpy(r4.led_b, m->u.leds.btn, sizeof r4.led_b);
        memcpy(r4.led_k, m->u.leds.key, sizeof r4.led_k);
        return;                          /* (the lights only: no redraw) */
    case R4P_STATUS:
        r4.st = m->u.status;
        break;
    case R4P_TOAST:
        memcpy(r4.toast, m->u.toast.text, sizeof r4.toast);
        r4.toast_until = plat_ms() + (m->u.toast.dur100ms ? m->u.toast.dur100ms * 100u : 1500u);
        if (ann_on())
            ann_say(r4.toast, 0, ANN_NOW);
        break;
    case R4P_LIST:
        r4.list = m->u.list;
        break;
    default:
        return;
    }
    r4.dirty = 1;
}
static void r4_connection(void *u, int up)
{
    (void)u;
    r4.connected = (uint8_t)(up != 0);
    if (!up) {
        r4.have_page = 0;
        r4.list.total = 0;
        r4.big = -1;
        memset(r4.led_b, 0, sizeof r4.led_b);
        memset(r4.led_k, 0, sizeof r4.led_k);
    }
    r4.dirty = 1;
}
static void r4_list_selection(void *u, uint8_t i) { (void)u; r4.list.sel = i; r4.dirty = 1; }
static void r4_list_closed(void *u) { (void)u; r4.list.total = 0; r4.dirty = 1; }

static void r4_init(void)                /* once, the first time RUN4's mode is chosen */
{
    r4ctl_callbacks_t cb;
    const char *v = EN_VERSION;
    uint32_t major = 0, minor = 0;
    for (; *v >= '0' && *v <= '9'; v++)  /* "1.6.1": 1, 6 (a name without numbers: 0.0) */
        major = major * 10u + (uint32_t)(*v - '0');
    if (*v == '.')
        for (v++; *v >= '0' && *v <= '9'; v++)
            minor = minor * 10u + (uint32_t)(*v - '0');
    memset(&cb, 0, sizeof cb);
    cb.send_sysex = r4_send_sysex;
    cb.send_midi = r4_send_midi;
    cb.message = r4_message;
    cb.connection = r4_connection;
    cb.list_selection = r4_list_selection;
    cb.list_closed = r4_list_closed;
    r4.big = -1;
    r4.ok = (uint8_t)r4ctl_init(&r4.c, &cb, (uint8_t)(major > 127u ? 127u : major), (uint8_t)(minor > 127u ? 127u : minor));
    if (r4.ok)
        r4ctl_set_mode(&r4.c, R4CTL_LOCAL);
}

/* the main loop's SysEx frames: the screen reader's, the editor's, RUN4's; anything else is left for the updater */
static int run4_frame(const uint8_t *p, uint32_t n)
{
    if (n < 4u || p[0] != 0x7Du || p[1] != 0x52u || p[2] != 0x34u)
        return 0;
    if (r4.ok)
        r4ctl_receive_sysex_payload(&r4.c, p, n);
    return 1;                            /* (RUN4's, taken even before the first choice: nobody else wants it) */
}
static void run4_pump(void)              /* also between a frame's bands: one frame is held at a time (usb.c) */
{
    const uint8_t *p;
    uint32_t n;
    const uint32_t now = plat_ms();
    if (run4_frame_take(&p, &n) && (ann_frame(p, n, now) || link_frame(p, n, now) || run4_frame(p, n)))
        run4_frame_done();
}

/* ---------------------------------------------------------------- the panel --- */
static int r4_push(uint32_t id, int down)
{
    if ((uint8_t)(r4.qw - r4.qr) >= RUN4_QN)
        return 0;
    r4.q[r4.qw % RUN4_QN] = (uint8_t)(id | (down ? 0x80u : 0u));
    r4.qw++;
    return 1;
}
static void r4_flush(void)               /* in order; a change that finds no room waits (the rest behind it) */
{
    while (r4.qr != r4.qw) {
        const uint8_t e = r4.q[r4.qr % RUN4_QN];
        const uint32_t id = e & 0x7Fu;
        const int down = e >> 7;
        if (id < RUN4_KEY0) {
            if (r4.on && r4.connected) {     /* (unpaired, or back in AISLING's: RUN4 is not told) */
                if (!r4ctl_button(&r4.c, (uint8_t)id, down))
                    return;
                r4.sent_btn = down ? r4.sent_btn | 1u << id : r4.sent_btn & ~(1u << id);
            }
        } else {
            const uint32_t k = id - RUN4_KEY0, m = 1u << k;
            if (down && r4.on) {
                if (!r4ctl_note_on(&r4.c, 0, (uint8_t)(RUN4_NOTE0 + k), RUN4_VEL))
                    return;
                r4.keys_on |= m;
            } else if (!down && (r4.keys_on & m)) {
                if (!r4ctl_note_off(&r4.c, 0, (uint8_t)(RUN4_NOTE0 + k)))
                    return;
                r4.keys_on &= ~m;
            }
        }
        r4.qr++;
    }
}
static void r4_scan(uint32_t now)        /* RUN4's mode: the panel's changes queued, the knobs summed */
{
    const uint32_t btn = plat_buttons(), keys = plat_keys();
    uint32_t i, ch = (btn ^ r4.scan_btn) & ~RUN4_OCTS;
    int k;
    for (i = 0; i < NB; i++)
        if ((ch >> i & 1u) && r4_push(i, (int)(btn >> i & 1u)))
            r4.scan_btn ^= 1u << i;
    for (k = 0; k < 2; k++) {            /* OCT- and OCT+: late, never the pair */
        const uint32_t b = k ? B_OCTUP : B_OCTDN, m = 1u << b;
        if (r4.both) {
            r4.oct_t[k] = 0;             /* (the pair: not sent; one sent already is let go as usual) */
            if (!(btn & m) && (r4.scan_btn & m) && r4_push(b, 0))
                r4.scan_btn &= ~m;
        } else if (btn & m) {
            if (r4.scan_btn & m)
                continue;
            if (!r4.oct_t[k])
                r4.oct_t[k] = now | 1u;
            else if (now - r4.oct_t[k] >= RUN4_OCT_WAIT && r4_push(b, 1)) {
                r4.scan_btn |= m;
                r4.oct_t[k] = 0;
            }
        } else if (r4.scan_btn & m) {
            if (r4_push(b, 0))
                r4.scan_btn &= ~m;
        } else if (r4.oct_t[k] && (uint8_t)(r4.qw - r4.qr) <= RUN4_QN - 2u) {
            r4_push(b, 1);               /* a tap: down and up together */
            r4_push(b, 0);
            r4.oct_t[k] = 0;
        }
    }
    ch = keys ^ r4.scan_keys;
    for (i = 0; i < NKEYS; i++)
        if ((ch >> i & 1u) && r4_push(RUN4_KEY0 + i, (int)(keys >> i & 1u)))
            r4.scan_keys ^= 1u << i;
    for (k = 0; k < NE; k++)
        r4.acc[k] += plat_enc(k);
}
static void r4_send_knobs(uint32_t now)
{
    int k;
    for (k = 0; k < NE; k++) {
        int32_t d = r4.acc[k];
        if (!d)
            continue;
        if (!r4.connected) {             /* (unpaired: turns are not kept for later) */
            r4.acc[k] = 0;
            continue;
        }
        d = d > 63 ? 63 : d < -63 ? -63 : d;
        if (!r4ctl_encoder(&r4.c, (uint8_t)k, (int)d))
            break;
        r4.acc[k] -= d;
        if (k >= EN_K1) {
            r4.turn_t[k - EN_K1] = now;
            r4.dirty = 1;                /* (its tile framed) */
        }
    }
    r4ctl_master(&r4.c, (uint16_t)(plat_master_raw() * 16383u / 1023u));
}

static void r4_enter(void)
{
    const uint32_t now = plat_ms();
    int k;
    if (!r4.opted) {
        r4.opted = 1;
        r4_init();
    }
    if (!r4.ok)
        return;
    r4ctl_set_mode(&r4.c, R4CTL_CONTROLLER);
    r4.on = 1;
    r4.scan_btn = r4.sent_btn = 0;
    r4.scan_keys = plat_keys();          /* (keys held now are AISLING's: their release is not sent) */
    r4.oct_t[0] = r4.oct_t[1] = 0;
    for (k = 0; k < NE; k++) {
        (void)plat_enc(k);
        r4.acc[k] = 0;
    }
    r4.said[0] = 0;
    r4.dirty = 1;
    r4.drawn_t = now;
    lcd_fill(0, 0, 240, 240, K_BG);
    if (ann_on()) {
        ann_say("RUN4 controller", 0, ANN_NOW);
        sp_said = 1;
    }
}
static void r4_leave(void)
{
    uint32_t i;
    int k;
    for (i = 0; i < NB; i++)             /* what RUN4 holds, let go (no room: it stays; RUN4's next press mends it) */
        if ((r4.sent_btn >> i & 1u) && r4.connected && r4ctl_button(&r4.c, (uint8_t)i, 0))
            r4.sent_btn &= ~(1u << i);
    r4.qr = r4.qw = 0;
    for (i = 0; i < NKEYS; i++)          /* its notes off (queued: sent as there is room, from AISLING's mode too) */
        if (r4.keys_on >> i & 1u)
            r4_push(RUN4_KEY0 + i, 0);
    r4.sent_btn = r4.scan_btn = r4.scan_keys = 0;
    r4ctl_set_mode(&r4.c, R4CTL_LOCAL);
    r4.on = 0;
    for (k = 0; k < NE; k++) {
        (void)plat_enc(k);
        r4.acc[k] = 0;
    }
    ui.btn = plat_buttons() | link_v_btn;   /* (AISLING takes the panel as it is: no release does anything) */
    ui.btn_used = ui.btn;
    ui.keys = plat_keys() | link_v_keys;
    ui.act_t = ui.turn_t = plat_ms();
    memset(ui.sig, 0, sizeof ui.sig);    /* every band drawn again */
    lcd_fill(0, 0, 240, 240, K_BG);
    if (ann_on()) {
        ann_say("AISLING", 0, ANN_NOW);
        sp_said = 1;
    }
}

/* OCT- + OCT+ tapped together: the mode the other way. 1: just changed */
static int r4_watch(uint32_t now)
{
    const uint32_t btn = plat_buttons();
    if ((btn & RUN4_OCTS) == RUN4_OCTS) {
        if (!r4.both) {
            r4.both = 1;
            r4.both_t = now;
        }
    } else if (r4.both && !(btn & RUN4_OCTS)) {
        r4.both = 0;
        if (now - r4.both_t < RUN4_TAP && !(btn & ~RUN4_OCTS)) {
            if (r4.on)
                r4_leave();
            else
                r4_enter();
            return 1;
        }
    }
    return 0;
}
static void r4_link(uint32_t now)        /* the link up while USB is (after the first choice), and the SDK's time */
{
    const uint8_t up = (uint8_t)(r4.opted && r4.ok && run4_usb_up());
    if (!r4.ok)
        return;
    if (up != r4.link) {
        r4.link = up;
        r4ctl_set_link(&r4.c, up);
    }
    r4ctl_poll(&r4.c, now);
}

/* ---------------------------------------------------------------- the screen --- */
static uint16_t r4_rgb(uint8_t r, uint8_t g, uint8_t b)   /* 0..127 a channel (the protocol's) */
{
    return (uint16_t)(((uint32_t)r >> 2) << 11 | ((uint32_t)g >> 1) << 5 | (uint32_t)b >> 2);
}
static const char *r4_fit(const felucca_font_t *f, const char *s, int32_t w)   /* cut to fit w */
{
    static char b[R4P_STR_MAX + 1];
    uint32_t n = 0;
    while (s[n] && n < R4P_STR_MAX)
        b[n] = s[n], n++;
    b[n] = 0;
    while (n && text_w(f, b) > w)
        b[--n] = 0;
    return b;
}
static void r4_num(char *d, uint32_t v)  /* decimal */
{
    char t[10];
    int n = 0;
    do
        t[n++] = (char)('0' + v % 10u), v /= 10u;
    while (v && n < 10);
    while (n)
        *d++ = t[--n];
    *d = 0;
}
static uint32_t r4_len(const char *s) { uint32_t n = 0; while (s[n]) n++; return n; }
static void r4_bar(int32_t x, int32_t y, int32_t w, int32_t h, const r4p_slot_t *s, uint16_t col)
{
    cv_rect(x, y, w, h, K_LINE);
    switch (s->kind) {
    case R4P_KIND_UNI:
        cv_rect(x, y, (int32_t)((uint32_t)w * s->value / 16383u), h, col);
        break;
    case R4P_KIND_BI: {
        const int32_t c = x + w / 2, v = (int32_t)(((int32_t)s->value - 8192) * (w / 2) / 8192);
        cv_rect(v < 0 ? c + v : c, y, v < 0 ? -v : v, h, col);
        cv_rect(c, y - 2, 1, h + 4, K_TEXT);
        break;
    }
    case R4P_KIND_ENUM: {
        const int32_t n = s->value >> 7, i = s->value & 127;
        int32_t j;
        if (n < 2 || n > 16)
            break;
        for (j = 0; j < n; j++) {
            const int32_t x0 = x + j * (w + 2) / n, x1 = x + (j + 1) * (w + 2) / n - 2;
            cv_rect(x0, y, x1 - x0, h, j == i ? col : K_DIM);
        }
        break;
    }
    case R4P_KIND_TOGGLE:
        if (s->value)
            cv_rect(x, y, w, h, col);
        break;
    default:
        break;
    }
}
static void r4_header(uint32_t now)
{
    const uint16_t col = r4.have_page ? r4_rgb(r4.page.r, r4.page.g, r4.page.b) : K_ACC;
    char t[24];
    cv_begin(240, 40, K_BG);
    cv_rect(0, 0, 5, 40, col);
    cv_text(12, 2, &FONT_B, r4_fit(&FONT_B, !r4.connected ? "RUN4 CTL" : r4.have_page ? r4.page.title : "RUN4", 150),
            K_TEXT);
    if (now < r4.toast_until)
        cv_text(12, 22, &FONT_XS, r4_fit(&FONT_XS, r4.toast, 224), K_ACC);
    else if (r4.have_page)
        cv_text(12, 22, &FONT_XS, r4_fit(&FONT_XS, r4.page.path[0] ? r4.page.path : r4.page.track, 150), K_DIM);
    if (r4.connected && r4.st.bpm10) {   /* the tempo; the bar and beat, green playing, red recording */
        uint32_t n;
        r4_num(t, r4.st.bpm10 / 10u);
        n = r4_len(t);
        t[n++] = '.', t[n++] = (char)('0' + r4.st.bpm10 % 10u), t[n] = 0;
        cv_text(232 - text_w(&FONT_XS, t), 4, &FONT_XS, t, K_DIM);
        r4_num(t, r4.st.bar);
        n = r4_len(t);
        t[n++] = '.';
        r4_num(t + n, (uint32_t)r4.st.beat + 1u);
        cv_text(232 - text_w(&FONT_S, t), 20, &FONT_S, t,
                (r4.st.flags & R4P_ST_REC) ? RGB(230, 70, 60) : (r4.st.flags & R4P_ST_PLAY) ? RGB(90, 200, 110) : K_TEXT);
    }
    cv_blit(0, 0);
}
/* the area under the header, 240 x 200, in two bands of 100 (oy: the band's top) */
static void r4_tiles(int32_t oy, uint32_t now)
{
    const uint16_t col = r4.have_page ? r4_rgb(r4.page.r, r4.page.g, r4.page.b) : K_ACC;
    int i;
    for (i = 0; i < R4P_NSLOTS; i++) {
        const r4p_slot_t *s = &r4.page.slot[i];
        const int32_t x = (i & 1) * 120 + 2, y = (i >> 1) * 100 + 2 - oy, w = 116, h = 96;
        const int turned = now - r4.turn_t[i] < RUN4_TURN_MS;
        cv_rect(x, y, w, h, turned ? col : K_PANEL);
        cv_rect(x + 2, y + 2, w - 4, h - 4, K_PANEL);
        if (s->kind == R4P_KIND_EMPTY && !s->name[0])
            continue;
        cv_text(x + 8, y + 6, &FONT_XS, r4_fit(&FONT_XS, s->name, w - 16), K_DIM);
        cv_text(x + 8, y + 30, &FONT_C, r4_fit(&FONT_C, s->text, w - 16), K_TEXT);
        if (s->kind != R4P_KIND_EMPTY)
            r4_bar(x + 8, y + 70, w - 16, 10, s, col);
    }
}
static void r4_big(int32_t oy)
{
    const r4p_slot_t *s = &r4.page.slot[r4.big];
    const uint16_t col = r4_rgb(r4.page.r, r4.page.g, r4.page.b);
    cv_text(12, 10 - oy, &FONT_XS, r4_fit(&FONT_XS, r4.page.path[0] ? r4.page.path : r4.page.title, 216), K_DIM);
    cv_text(12, 34 - oy, &FONT_B, r4_fit(&FONT_B, s->name, 216), K_TEXT);
    cv_text(12, 70 - oy, &FONT_L, r4_fit(&FONT_L, s->text, 216), col);
    if (s->kind != R4P_KIND_EMPTY)
        r4_bar(12, 130 - oy, 216, 20, s, col);
}
static void r4_list_rows(int32_t oy)
{
    const uint16_t col = r4_rgb(r4.list.r, r4.list.g, r4.list.b);
    uint32_t i;
    cv_text(12, 4 - oy, &FONT_XS, r4_fit(&FONT_XS, r4.list.title, 216), col);
    for (i = 0; i < r4.list.n && i < R4P_LIST_ROWS; i++) {
        const int32_t y = 24 + (int32_t)i * 25 - oy;
        const int sel = r4.list.first + i == r4.list.sel;
        if (sel)
            cv_rect(4, y - 2, 232, 24, col);
        cv_text(12, y, &FONT_S, r4_fit(&FONT_S, r4.list.item[i], 216), sel ? K_BG : K_TEXT);
    }
}
static void r4_waiting(int32_t oy)
{
    text_c(120, 50 - oy, &FONT_S, r4.link ? "Waiting for RUN4" : "Connect USB", K_TEXT);
    text_c(120, 76 - oy, &FONT_XS, "RUN4 1.9 on, the FM-1 as its controller", K_DIM);
    text_c(120, 150 - oy, &FONT_XS, "OCT- and OCT+ together: back to AISLING", K_DIM);
}
static void r4_draw(uint32_t now)
{
    int32_t band;
    if (r4.big >= 0 && now >= r4.big_until) {
        r4.big = -1;
        r4.dirty = 1;
    }
    if (r4.toast_until && now >= r4.toast_until) {
        r4.toast_until = 0;
        r4.dirty = 1;
    }
    if (r4.turn_t[0] | r4.turn_t[1] | r4.turn_t[2] | r4.turn_t[3]) {   /* a tile's frame going */
        int i;
        for (i = 0; i < 4; i++)
            if (r4.turn_t[i] && now - r4.turn_t[i] >= RUN4_TURN_MS) {
                r4.turn_t[i] = 0;
                r4.dirty = 1;
            }
    }
    if (!r4.dirty && now - r4.drawn_t < 1000u)
        return;
    r4.dirty = 0;
    r4.drawn_t = now;
    if (r4.have_page && ann_on() && memcmp(r4.said, r4.page.title, sizeof r4.said)) {
        memcpy(r4.said, r4.page.title, sizeof r4.said);
        ann_say(r4.page.title, 0, ANN_NOW);
    }
    r4_header(now);
    for (band = 0; band < 200; band += 100) {
        run4_pump();                     /* (a frame that came meanwhile, taken: the next waits in its place) */
        cv_begin(240, 100, K_BG);
        if (!r4.connected || !r4.have_page)
            r4_waiting(band);
        else if (r4.list.total)
            r4_list_rows(band);
        else if (r4.big >= 0)
            r4_big(band);
        else
            r4_tiles(band, now);
        cv_blit(0, 40u + (uint32_t)band);
    }
}
static void r4_leds(uint32_t now)
{
    const int blink = (now / 250u) & 1u;
    uint32_t b = 0, k = 0, i;
    int dim = 0;
    for (i = 0; i < R4P_NBTN && i < NB; i++) {
        const uint8_t s = r4.led_b[i];
        dim |= s == R4P_LED_DIM;
        if (s == R4P_LED_ON || (s == R4P_LED_BLINK && blink))
            b |= 1u << i;
    }
    for (i = 0; i < R4P_NKEY && i < NKEYS; i++) {
        const uint8_t s = r4.led_k[i];
        dim |= s == R4P_LED_DIM;
        if (s == R4P_LED_ON || (s == R4P_LED_BLINK && blink))
            k |= 1u << i;
    }
    plat_play_red(0);
    plat_glow(dim);                      /* (dim: the panel's glow, the nearest the FM-1 has) */
    plat_leds(b, k);
    link_lit_b = b, link_lit_k = k;
}

/* ---------------------------------------------------------------- from ui.c --- */
static int run4_on(void) { return r4.on; }
static int run4_frame_tick(void)         /* each frame: 1 when RUN4's mode had the frame */
{
    const uint32_t now = plat_ms();
    if (!sl.asleep && r4_watch(now) && !r4.on)
        return 0;                        /* (back in AISLING's: its frame. Asleep, the pair only wakes) */
    if (r4.opted)
        r4_link(now);
    if (!r4.on) {
        r4_flush();                      /* (notes off still owed) */
        return 0;
    }
    r4_scan(now);
    r4_flush();
    r4_send_knobs(now);
    midi_in();                           /* (MIDI from outside still plays AISLING) */
    prog_take();
    nudge_tick();
    jr_tick();
    dy_tick();
    mac_take();
    autosave();
    undo_tick();
    ui.act_t = now;                      /* (no sleep timer while RUN4 has the panel) */
    r4_draw(now);
    r4_leds(now);
    ann_tick(now);
    link_tick(now);
    ui.frame++;
    return 1;
}
static int run4_input_tick(void)         /* between frames: 1 when RUN4's mode had the panel */
{
    const uint32_t now = plat_ms();
    if (!sl.asleep && r4_watch(now) && !r4.on)
        return 0;
    if (!r4.on)
        return 0;
    r4_scan(now);
    r4_flush();
    return 1;
}
