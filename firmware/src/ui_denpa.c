/* SPDX-License-Identifier: GPL-3.0-only */
/* Denpa FM-1: Denpa's screen, the visualiser's 13th style and the one the FM-1 starts on. Denpa the frog tengu
 * lives on a little hill at night: he bobs and hops to what you play, and grows sleepy when it is quiet. Around
 * him, what a player needs: the selected track and its sound, the battery and USB (top); play / stop, tempo,
 * octave and recording, the four tracks lighting as they sound, and the selected track's 16 steps (bottom).
 * Drawn only in the Kami 16 colours, every pixel full colour (the pixel font is on / off). It reads what the
 * visualiser already keeps (vs: the tracks' levels and note starts, ui_vis.c) and the transport clock; no
 * cost to the audio. Drawn in the visualiser's two bands of 120 rows. */
#include "denpa_sprites.h"                          /* tools/gen_denpa.py */

/* KAMI16: gfx.c */
#define DN_HELLO 9u                                 /* (a bubble, not a mood) */
#define KK(i) KAMI16[K_##i]
static const uint8_t DN_TRK[4] = {K_g, K_P, K_a, K_s};   /* the tracks: 1 green, 2 pink, 3 amber, drums sage (as KAMI's) */
#define DN_Y0 21                                    /* the scene: rows 21 .. 167 */
#define DN_GROUND 150                               /* the hill's top under Denpa */
#define DN_PANEL 168                                /* the bottom panel */
#define DN_NOTES 6u
static struct {
    uint32_t last_snd, mood_t, said_t, hop_t, blink;
    uint8_t mood, said, energy, heard;
    struct { int16_t x, y; uint8_t c, life; } n[DN_NOTES];   /* notes floating up */
    uint8_t ni;
} dn;

/* the 4 x 4 ordered dither */
static const uint8_t DN_BAYER[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};

/* Denpa: frame f (mood * 2 + 0 | 1) at x, y, each pixel s x s */
static void dn_sprite(uint32_t f, int32_t x, int32_t y, int32_t s)
{
    const uint8_t *p = DENPA_RLE + DENPA_OFF[f], *e = DENPA_RLE + DENPA_OFF[f + 1u];
    uint32_t i = 0;
    for (; p < e; p++) {
        uint32_t c = *p >> 4, n = (*p & 15u) + 1u;
        if (c == 15u) {
            i += n;
            continue;
        }
        for (; n; n--, i++)
            cv_rect(x + (int32_t)(i & 31u) * s, y + (int32_t)(i >> 5) * s, s, s, KAMI16[DENPA_PAL[c]]);
    }
}

/* a quaver, 6 x 9 */
static void dn_note(int32_t x, int32_t y, uint16_t c)
{
    cv_rect(x + 3, y, 1, 7, c);
    cv_rect(x + 4, y, 2, 1, c);
    cv_rect(x + 5, y + 1, 1, 2, c);
    cv_rect(x, y + 6, 4, 3, c);
    cv_rect(x + 1, y + 5, 2, 1, c);
}

/* the night: a dithered sky, stars, the moon, the hills (rows DN_Y0 .. DN_PANEL - 1) */
static void dn_scene(uint32_t t)
{
    int32_t y, x;
    static const uint8_t SKY[4] = {K_k, K_N, K_V, K_v};
    for (y = DN_Y0; y < DN_PANEL; y++) {
        int32_t yy = y + cv_oy;
        uint32_t q, band, f;
        if (yy < 0 || yy >= (int32_t)cv_h)
            continue;
        q = (uint32_t)(y - DN_Y0) * 3u * 16u / (DN_GROUND - DN_Y0);   /* 0 .. 47: three bands of 16 */
        band = q / 16u;
        f = q % 16u;
        if (band > 2u)
            band = 2u, f = 15u;
        for (x = 0; x < 240; x++)
            cv_px[(uint32_t)yy * 240u + (uint32_t)x] =
                swap16(KAMI16[SKY[band + (DN_BAYER[(y & 3) * 4 + (x & 3)] < f)]]);
    }
    {   /* the stars (a fixed scatter; a few twinkle) */
        uint32_t r = 0x9E3779B9u, k;
        for (k = 0; k < 34u; k++) {
            int32_t sx, sy;
            r = r * 1664525u + 1013904223u;
            sx = (int32_t)(r >> 8) % 240;
            sy = DN_Y0 + 2 + (int32_t)((r >> 20) % 70u);
            if ((k + t / 20u) % 9u == 0u)
                continue;
            cv_rect(sx, sy, 1, 1, k % 3u ? KK(m) : KK(p));
        }
    }
    for (y = -10; y <= 10; y++)                     /* the moon, lit from the left, two craters */
        for (x = -10; x <= 10; x++)
            if (x * x + y * y < 104)
                cv_rect(200 + x, 46 + y, 1, 1, x * x + y * y > 60 && x + y > 2 ? KK(p) : KK(w));
    cv_rect(196, 42, 3, 2, KK(m));
    cv_rect(203, 49, 2, 2, KK(m));
    for (x = 0; x < 240; x++) {                     /* the far hills, then Denpa's hill */
        int32_t far = 118 + ((isin((uint32_t)x * 5u + 300u) * 9) >> 15) + ((isin((uint32_t)x * 13u) * 3) >> 15);
        int32_t dx = x - 120, near = DN_GROUND - 4 + dx * dx / 700;
        cv_rect(x, far, 1, DN_PANEL - far, KK(D));
        cv_rect(x, far, 1, 1, KK(d));
        if (near < DN_PANEL) {
            cv_rect(x, near, 1, DN_PANEL - near, KK(d));
            cv_rect(x, near, 1, 2, KK(g));
            if (((x * 7) % 11) == 0)
                cv_rect(x, near + 4 + x % 5, 1, 2, KK(G));
        }
    }
}

/* the top bar: the selected track and its sound, USB, the battery */
static void dn_head(void)
{
    char b[16];
    uint32_t sel = song.sel & 3u;
    cv_rect(0, 0, 240, 20, KK(V));
    cv_rect(0, 20, 240, 1, KK(v));
    if (ui.msg_t) {                                 /* a message takes the bar, as everywhere */
        cv_text(6, 2, &FONT_S, ui.msg, KK(w));
        return;
    }
    cv_rect(3, 2, 16, 16, KAMI16[DN_TRK[sel]]);
    b[0] = (char)('1' + sel);
    b[1] = 0;
    cv_text(7, 2, &FONT_S, b, KK(k));
    if (sel == TRK_DRUM)
        str_cpy(b, DRUM_KIT_NAMES[drum_kit()], sizeof b);
    else
        trk_short_name(sel, b);
    b[13] = 0;
    cv_text(25, 2, &FONT_S, b, KK(w));
    {
        int32_t lvl = batt_shown(), k, bx = 217;
        cv_rect(bx, 5, 17, 10, KK(m));
        cv_rect(bx + 1, 6, 15, 8, KK(V));
        cv_rect(bx + 17, 8, 2, 4, KK(m));
        for (k = 0; k < lvl; k++)
            cv_rect(bx + 2 + k * 5, 7, 4, 6, lvl == 1 && batt_level() <= 1 ? KK(a) : KK(g));
        if (usb.config && !usb.suspended)
            cv_text(bx - 30, 2, &FONT_S, "USB", KK(s));
    }
}

/* the bottom: transport and tempo, the four tracks, the selected track's steps */
static void dn_panel(void)
{
    char b[12];
    uint32_t i, j, sel = song.sel & 3u;
    const track_t *t = &trk[sel];
    uint32_t len = (uint32_t)clamp(t->p[P_SLEN], 1, 64), pos = t->seq_idx % len, bank = song.playing ? pos / 16u : 0u;
    int32_t x;
    cv_rect(0, DN_PANEL, 240, 240 - DN_PANEL, KK(k));
    cv_rect(0, DN_PANEL, 240, 1, KK(P));
    if (song.playing) {                             /* > play, square stop */
        for (i = 0; i < 6u; i++)
            cv_rect(6 + (int32_t)i, 173 + (int32_t)i, 1, 12 - 2 * (int32_t)i, KK(g));
    } else {
        cv_rect(6, 174, 10, 10, KK(t));
    }
    fmt_int(b, song.g[G_BPM]);
    x = cv_text(22, 171, &FONT_S, b, KK(w));
    x = cv_text(x + 4, 171, &FONT_S, "BPM", KK(s));
    if (song.octave) {
        str_cpy(b, song.octave > 0 ? "OCT+" : "OCT", sizeof b);
        fmt_int(b + str_len(b), song.octave);
        cv_text(x + 12, 171, &FONT_S, b, KK(a));
    }
    if (song.rec) {                                 /* recording armed or running */
        cv_rect(194, 171, 42, 17, (fm1_ms / 400u) & 1u && song.playing ? KK(p) : KK(P));
        cv_text(199, 171, &FONT_S, "REC", KK(k));
    }
    for (i = 0; i < 4u; i++) {                      /* the tracks: lit while they sound */
        int32_t tx = 4 + (int32_t)i * 59, lv = vs.lvl[i] * 34 / 1000;
        uint16_t c = KAMI16[DN_TRK[i]];
        if (i == sel)
            cv_rect(tx - 2, 190, 56, 20, KK(w));
        cv_rect(tx, 192, 52, 16, KK(N));
        cv_rect(tx + 1, 193, 14, 14, vs.flash[i] ? KK(w) : c);
        b[0] = (char)('1' + i);
        b[1] = 0;
        cv_text(tx + 4, 192, &FONT_S, b, KK(k));
        cv_rect(tx + 17, 198, 34, 4, KK(n));
        if (lv > 0)
            cv_rect(tx + 17, 198, lv, 4, c);
    }
    for (j = 0; j < 16u; j++) {                     /* the selected track's steps */
        uint32_t p = bank * 16u + j;
        int32_t sx = 4 + (int32_t)j * 14 + (j >= 8u ? 4 : 0);
        uint16_t c = p >= len ? KK(k) : trk_step_on(t, p) ? KAMI16[DN_TRK[sel]] : KK(n);
        cv_rect(sx, 216, 10, 14, c);
        if (j % 4u == 0u && p < len)
            cv_rect(sx, 231, 10, 1, KK(t));
        if (song.playing && p == pos)
            cv_rect(sx, 232, 10, 4, KK(w));
    }
}

/* how Denpa feels: the last sound, how much is being played */
static void dn_update(void)
{
    uint32_t now = fm1_ms, i, hit = 0, mood;
    if (!dn.said_t) {                               /* power-on: hello */
        dn.mood = DN_OK;
        dn.said = DN_HELLO;
        dn.said_t = now | 1u;
    }
    for (i = 0; i < 4u; i++)
        if (vs.flash[i] == 8u)
            hit++;
    if (hit || vs.lvl[4] > 120) {
        dn.last_snd = now;
        dn.heard = 1;
    }
    if (hit) {
        dn.hop_t = now;
        dn.energy = (uint8_t)(dn.energy + hit * 18u > 255u ? 255u : dn.energy + hit * 18u);
        for (i = 0; i < 4u && hit; i++)
            if (vs.flash[i] == 8u) {                /* a note floats up, in the track's colour */
                uint32_t k = dn.ni++ % DN_NOTES;
                dn.n[k].x = (int16_t)(60 + (int32_t)((now * 37u + i * 53u) % 120u));
                dn.n[k].y = 96;
                dn.n[k].c = DN_TRK[i];
                dn.n[k].life = 40;
            }
    }
    if (dn.energy)
        dn.energy = (uint8_t)(dn.energy > 3u ? dn.energy - 3u : 0u);
    for (i = 0; i < DN_NOTES; i++)
        if (dn.n[i].life) {
            dn.n[i].life--;
            dn.n[i].y = (int16_t)(dn.n[i].y - 2);
            dn.n[i].x = (int16_t)(dn.n[i].x + ((isin((uint32_t)dn.n[i].life * 40u + i * 200u) * 2) >> 15));
        }
    {
        uint32_t quiet = dn.heard ? now - dn.last_snd : now + 1500u;   /* (power-on: awake, waiting) */
        mood = quiet < 1500u ? (dn.energy > 120u || vs.lvl[4] > 700 ? DN_ELATED : DN_HAPPY)
             : quiet < 9000u ? DN_OK : DN_SLEEPY;
    }
    if (mood != dn.mood) {
        if (mood == DN_SLEEPY || dn.mood == DN_SLEEPY || (mood == DN_ELATED && now - dn.said_t > 12000u)) {
            dn.said = (uint8_t)mood;
            dn.said_t = now;
        }
        dn.mood = (uint8_t)mood;
        dn.mood_t = now;
    }
}

static void dn_bubble(const char *s)
{
    int32_t w = text_w(&FONT_S, s) + 12, x = 120 - w / 2;
    cv_rect(x, 28, w, 20, KK(k));
    cv_rect(x + 1, 29, w - 2, 18, KK(w));
    cv_rect(116, 48, 7, 2, KK(k));
    cv_rect(117, 47, 5, 2, KK(w));
    cv_rect(118, 50, 3, 2, KK(k));
    cv_text(x + 6, 30, &FONT_S, s, KK(V));
}

/* one band (cv_oy picks it) */
static void denpa_band(void)
{
    uint32_t now = fm1_ms, f, bq = vis_beat_q8(), i;
    int32_t y = DN_GROUND - 96 + 6, hop = 0;
    dn_scene(now / 50u);
    if (dn.mood <= DN_HAPPY) {                      /* on the beat when playing, else to the notes */
        f = song.playing ? (bq >> 7) & 1u : (now / 260u) & 1u;
        if (now - dn.hop_t < 220u)
            hop = (int32_t)(220u - (now - dn.hop_t)) / 22;
    } else {
        f = (now / (dn.mood == DN_SLEEPY ? 1300u : 750u)) & 1u;
    }
    cv_rect(78, DN_GROUND + 1, 84, 3, KK(D));      /* his shadow */
    dn_sprite(dn.mood * 2u + f, 72, y - hop, 3);
    for (i = 0; i < DN_NOTES; i++)
        if (dn.n[i].life)
            dn_note(dn.n[i].x, dn.n[i].y, KAMI16[dn.n[i].life > 8u ? dn.n[i].c : K_t]);
    if (now - dn.said_t < 2600u)
        dn_bubble(dn.said == DN_SLEEPY ? "ZZZ... PLAY ME A SONG" : dn.said == DN_ELATED ? "YAY!" :
                  dn.said == DN_HELLO ? "HI! PLAY ME!" : "I'M AWAKE!");
    else if (dn.mood == DN_SLEEPY && (now / 6000u) % 3u == 2u)
        dn_bubble("PRESS A KEY!");
    dn_head();
    dn_panel();
}

static void denpa_draw(void)
{
    dn_update();
    denpa_band();
}
