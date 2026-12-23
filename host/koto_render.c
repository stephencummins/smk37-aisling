/* SPDX-License-Identifier: GPL-3.0-only */
/* The Koto alone, stopped, on the keys, to a WAV: koto_render OUT.wav chord|solo|harp|dulcimer|koto|one:NOTE|held:KEY|sheld:KEY|long:KEY|slong:KEY|air|sair
 *   chord: the F key held (F A C E G, rolled), twice; solo: the chord, a few taps, the chord
 *   harp, dulcimer, koto: the same five notes on that voice, for the ear to compare; one:N a single note, for tuning
 *   held:KEY a key held 1 s, then 4 s, sheld the same on the Shamisen; air, sair: a little tune on the keys, low strings,
 *   pushes and flourishes (air for the Koto, sair the Shamisen)
 *   cc -O2 -ffp-contract=off -D_GNU_SOURCE -DEN_HOST -Ifirmware/src/dsp -o build/host/koto_render host/koto_render.c \
 *      firmware/src/dsp/amb.c -lm */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "amb.h"
void en_midi_out(uint32_t st, uint32_t d1, uint32_t d2) { (void)st, (void)d1, (void)d2; }
static FILE *f;
static uint32_t total;
static int pk;
static void w(uint32_t v, int n) { while (n--) fputc((int)(v & 255), f), v >>= 8; }
static void run(double s)
{
    static int32_t b[512];
    int n = (int)(s * 44100.0), j;
    while (n > 0) {
        const int k = n > 256 ? 256 : n;
        en_render(b, (uint32_t)k, 2048);
        for (j = 0; j < 2 * k; j++) {
            const int v = b[j] >> 8;
            pk = abs(v) > pk ? abs(v) : pk;
            w((uint32_t)(uint16_t)(int16_t)v, 2);
        }
        total += (uint32_t)k, n -= k;
    }
}
static void key(int d, double held, double after) { en_lead_key(d, 1), run(held), en_lead_key(d, 0), run(after); }
int main(int c, char **v)
{
    static const int N[5] = {53, 57, 60, 64, 67};
    int16_t par[P_NPARAMS];
    uint16_t pool;
    const char *m = c > 2 ? v[2] : "chord";
    int i, r;
    if (c < 2 || !(f = fopen(v[1], "wb")))
        return 2;
    for (i = 0; i < 44; i++)
        fputc(0, f);
    en_init();
    en_piece(0, par, &pool);
    for (i = 0; i < P_NPARAMS; i++)
        if (i != P_TUNE && i != P_MIDI)
            en_set(i, par[i]);
    en_set(P_ROOT, 5), en_set(P_MODE, MODE_IONIAN), en_pool(0xAB5u);
    en_set(P_SVOICE, !strcmp(m, "harp") ? 5 : !strcmp(m, "dulcimer") ? 7 : *m == 's' && strcmp(m, "solo") ? EN_SV_SHAM : EN_SV_KOTO);
    en_set(P_SEQOCT, 0);
    en_keys(1);
    run(0.2);
    for (i = 3; i + 1 < c; i += 2)               /* (then PARAM VALUE pairs, by number) */
        en_set(atoi(v[i]), atoi(v[i + 1]));
    run(0.2);
    if (strstr(m, "long:"))                      /* D Hirajoshi, one key held 11 s: the figures in turn */
        en_set(P_ROOT, 2), en_set(P_MODE, MODE_HIRAJOSHI), en_pool(0x18Du), en_set(P_TEMPO, 66), run(0.1),
            key(atoi(strchr(m, ':') + 1), 11.0, 4.0);
    else if (strstr(m, "held:"))
        i = atoi(strchr(m, ':') + 1), key(i, 1.0, 1.5), key(i, 4.0, 2.5);
    else if (strstr(m, "air")) {
        /* D Hirajoshi (0 2 3 7 8), nobody's tune: key, held, after */
        static const float A[][3] = {{0, 0.7f, 0.1f}, {7, 0.9f, 0.1f}, {8, 0.1f, 0.3f}, {7, 0.1f, 0.3f}, {6, 1.0f, 0.2f},
            {2, 0.1f, 0.3f}, {0, 0.1f, 0.5f}, {8, 0.1f, 0.3f}, {9, 0.1f, 0.3f}, {10, 3.6f, 0.4f}, {0, 0.1f, 0.4f},
            {9, 0.1f, 0.2f}, {8, 0.1f, 0.2f}, {7, 0.9f, 0.2f}, {1, 0.1f, 0.3f}, {6, 0.1f, 0.3f}, {5, 3.4f, 0.4f},
            {0, 0.8f, 3.0f}};
        en_set(P_ROOT, 2), en_set(P_MODE, MODE_HIRAJOSHI), en_pool(0x18Du), en_set(P_TEMPO, 66), run(0.1);
        for (i = 0; i < (int)(sizeof A / sizeof *A); i++)
            key((int)A[i][0], A[i][1], A[i][2]);
    } else if (!strncmp(m, "one:", 4))
        en_note(1, atoi(m + 4), 100), run(4.0);
    else if (!strcmp(m, "chord"))
        key(0, 3.0, 3.0), key(0, 3.0, 5.0);
    else if (!strcmp(m, "solo")) {
        static const int D[9] = {9, 8, 6, 5, 4, 2, 4, 1, 0};
        key(0, 2.6, 0.6);
        for (i = 0; i < 8; i++)
            key(D[i], 0.1, i == 3 ? 0.85 : 0.35);
        run(0.4), key(0, 3.0, 5.0);
    } else
        for (r = 0; r < 2; r++) {
            for (i = 0; i < 5; i++)
                en_note(1, N[i], i ? 80 : 100), run(i ? 0.095 : 0.13);
            run(3.5);
        }
    fseek(f, 0, SEEK_SET);
    fwrite("RIFF", 1, 4, f), w(36 + total * 4, 4), fwrite("WAVEfmt ", 1, 8, f), w(16, 4), w(1, 2), w(2, 2);
    w(44100, 4), w(176400, 4), w(4, 2), w(16, 2), fwrite("data", 1, 4, f), w(total * 4, 4);
    fclose(f);
    printf("%s: %.1f s, peak %.3f\n", m, total / 44100.0, pk / 32768.0);
    return 0;
}
