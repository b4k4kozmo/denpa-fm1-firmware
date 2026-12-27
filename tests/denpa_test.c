/* SPDX-License-Identifier: GPL-3.0-only */
/* Denpa FM-1: Denpa's screen on the real UI (tests/ui_pages_test.c's doubles: the panel, the audio between frames).
 * Renders it to DIR/denpa-*.ppm in each mood and checks:
 *   power-on     Denpa's screen is the first one, over the TRACKS screen
 *   colours      every pixel of it is one of the Kami 16 (RGB565), in every state drawn
 *   moods        playing: happy / elated; stopped 3 s: ok; 12 s: sleepy; a key wakes him
 *   HOME         Denpa -> TRACKS -> Denpa; from a page (LFO): back to Denpa
 *   the synth    keys still sound on his screen; a layer held shows its screen and he comes back
 *   bounds       10000 frames of random use keep every draw on the screen (lcd_blit asserts) */
#define UI_PAGES_MAIN ui_pages_main
#include "ui_pages_test.c"

static int kami_only(uint32_t *bad)
{
    uint32_t i, k;
    *bad = 0;
    for (i = 0; i < 240u * 240u; i++) {
        uint16_t p = swap16(screen[i]);
        int ok = 0;
        for (k = 0; k < 16u; k++)
            ok |= p == KAMI16[k];
        if (!ok && !(*bad)++)
            printf("denpa: pixel %u,%u is %04x, not Kami 16\n", i % 240u, i / 240u, p);
    }
    return *bad == 0;
}
static uint32_t lit_rows(uint32_t y0, uint32_t y1)    /* pixels that are not the sky's darkest */
{
    uint32_t n = 0, i;
    for (i = y0 * 240u; i < y1 * 240u; i++)
        n += swap16(screen[i]) != KAMI16[K_k];
    return n;
}
static void groove(void)
{
    uint32_t j, k;
    static const uint8_t BASS[2] = {38, 34};
    for (j = 0; j < NTRK; j++) { steps_clear(&trk[j]); trk[j].p[P_SLEN] = 16; }
    for (j = 0; j < 16u; j++) {
        step_t *sp;
        if (!(j & 1u)) { sp = &trk[0].step[j]; sp->n = 1; sp->note[0] = (uint8_t)(BASS[j / 8u] + ((j & 2u) ? 12 : 0)); sp->time = ST_NOTE; sp->vel = 100; }
        if ((j % 4u) == 2u) { sp = &trk[1].step[j]; sp->n = 3; sp->note[0] = 65; sp->note[1] = 69; sp->note[2] = 72; sp->time = ST_NOTE; sp->vel = 100; }
        if (!(j % 8u)) { sp = &trk[2].step[j]; sp->n = 2; sp->note[0] = 57; sp->note[1] = 64; sp->time = ST_NOTE; sp->vel = 100; }
        memset(&TDRUM->dstep[j], 0, sizeof(dstep_t));
        if (!(j % 4u)) dstep_set(&TDRUM->dstep[j], 0, LV_NORM, 0);
        if ((j % 8u) == 4u) dstep_set(&TDRUM->dstep[j], 3, LV_NORM, 0);
        dstep_set(&TDRUM->dstep[j], 4, (j & 1u) ? LV_SOFT : LV_NORM, 0);
        for (k = 0; k < 4u; k++) trk[k].seq_active = 1;
    }
}
static void shot(const char *name, const char *what)
{
    uint32_t bad;
    char m[96];
    ui.force = 1; frames(2);
    ppm(name);
    snprintf(m, sizeof m, "%s: Kami 16 only", what);
    check(kami_only(&bad), m);
}

int main(int argc, char **argv)
{
    uint32_t i, peak = 0;
    outdir = argc > 1 ? argv[1] : "build/host";
    bank_resolve();
    panel = PANEL_DEFAULT;                          /* (as tests/ui_pages_test.c sets up the FM-1) */
    layers_init();
    settings.magic = 0; settings_init();            /* (the defaults of a first start: KAMI) */
    host_tracks_init();
    for (i = 0; i < NPART; i++) { set_engine_of(&trk[i], TRK_DEF[i][0]); apply_preset_to(&trk[i], TRK_DEF[i][1]); trk[i].engine = trk[i].eng_req; }
    TDRUM->p[P_E0] = DRUM_DEFAULT_KIT;
    go_home(); frames(30);
    check(vis_on && vis_style == 12u && vis_shown(), "power-on: Denpa's screen first");
    check(lit_rows(21, 168) > 5000u && lit_rows(168, 240) > 1000u, "power-on: the scene and the panel are drawn");
    shot("denpa-1-hello", "hello");
    check(dn.mood == DN_OK, "power-on: Denpa awake (ok)");

    groove();
    song.sel = 0;
    transport_req = 1; frames(90);
    check(song.playing && (dn.mood == DN_HAPPY || dn.mood == DN_ELATED), "playing: Denpa happy or elated");
    shot("denpa-2-playing", "playing");
    for (i = 0; i < 60u; i++) { frame(); if (dn.mood == DN_ELATED) break; }
    shot("denpa-3-dancing", "dancing");
    song.sel = 3; frames(40);
    shot("denpa-4-drums", "drums selected");
    song.sel = 0;

    transport_req = 2; frames(10);
    for (i = 0; i < 30u; i++) frames(10);       /* ~5 s quiet */
    check(!song.playing && dn.mood == DN_OK, "stopped 5 s: Denpa calm (ok)");
    for (i = 0; i < 50u; i++) frames(10);       /* ~13 s */
    check(dn.mood == DN_SLEEPY, "stopped 13 s: Denpa sleepy");
    shot("denpa-5-sleepy", "sleepy");
    for (i = 0; i < 40u && (fm1_ms / 6000u) % 3u != 2u; i++) frames(20);
    frames(4);
    shot("denpa-6-press-a-key", "asleep, asking for a key");

    {   /* a key: the synth plays on his screen, and he wakes */
        static int32_t o[CTL * 2];
        uint32_t b, j;
        fm1_in.notes |= 1u << 12;
        for (b = 0; b < 30u; b++) {
            frame();
            mix_block(o, CTL);
            for (j = 0; j < CTL * 2u; j++) { uint32_t a = (uint32_t)(o[j] < 0 ? -o[j] : o[j]); if (a > peak) peak = a; }
        }
        check(peak > 2000u, "a key on Denpa's screen still plays the synth");
        check(dn.mood == DN_HAPPY || dn.mood == DN_ELATED, "a key wakes Denpa");
        shot("denpa-7-woken", "woken by a key");
        fm1_in.notes &= ~(1u << 12); frames(4);
    }
    song.octave = 1; song.rec = 1; frames(6);
    shot("denpa-8-rec-oct", "recording armed, octave up");
    song.rec = 0; song.octave = 0;

    tap(B_HOME); frames(4);
    check(!vis_shown() && !vis_on, "HOME on Denpa: the TRACKS screen");
    tap(B_HOME); frames(4);
    check(vis_shown() && vis_style == 12u, "HOME on TRACKS: Denpa again");
    tap(B_LFO); frames(4);
    check(!vis_shown() && !strcmp(PAGES[ui.page].title, "LFO"), "a page button opens its page");
    tap(B_HOME); frames(4);
    check(vis_shown() && vis_style == 12u, "HOME on a page: back to Denpa");
    press(B_GLO); frames(70);
    check(ui.layer == LY_MIX, "a layer held shows its screen over Denpa");
    release(B_GLO); frames(4);
    check(vis_shown(), "... and Denpa comes back");

    check(settings.palette == PAL_KAMI && kami_on, "first start: the KAMI colours");
    {   /* every other screen of the synth on KAMI: only the Kami 16 colours reach the screen */
        static const uint8_t FAMS[] = {FAM_ENV, FAM_LFO, FAM_FX, FAM_ARP, FAM_EDIT, FAM_GLO};
        static const char *const FN[] = {"env", "lfo", "fx", "arp", "edit", "glo"};
        char nm[48];
        uint32_t k;
        transport_req = 1; frames(30);
        tap(B_HOME); frames(4);
        snprintf(nm, sizeof nm, "kami-tracks"); ppm(nm);
        { uint32_t bad; ui.force = 1; frames(2); ppm(nm); check(kami_only(&bad), "TRACKS screen on KAMI: Kami 16 only"); }
        for (k = 0; k < sizeof FAMS; k++) {
            uint32_t bad;
            open_family(FAMS[k]); ui.force = 1; frames(3);
            snprintf(nm, sizeof nm, "kami-%s", FN[k]); ppm(nm);
            snprintf(nm, sizeof nm, "%s page on KAMI: Kami 16 only", FN[k]);
            check(kami_only(&bad), nm);
        }
        go_home(); vis_open();
        for (k = 0; k < 12u; k++) {                 /* the other visualisers too */
            uint32_t bad;
            vis_style = (uint8_t)k; ui.force = 1; frames(4);
            snprintf(nm, sizeof nm, "kami-vis-%02u", k + 1u); ppm(nm);
            snprintf(nm, sizeof nm, "visualiser %u on KAMI: Kami 16 only", k + 1u);
            check(kami_only(&bad), nm);
        }
        vis_style = 12; ui.force = 1; frames(4);
        press(B_SEQ); frames(70); ppm("kami-layer-seq");
        { uint32_t bad; check(kami_only(&bad), "SEQ layer on KAMI: Kami 16 only"); }
        release(B_SEQ); frames(4);
        transport_req = 2; frames(6);
    }
    {   /* random use: every draw stays on the screen (lcd_blit asserts) */
        uint32_t r = 12345u, n;
        for (n = 0; n < 10000u; n++) {
            r = r * 1103515245u + 12345u;
            switch ((r >> 16) % 7u) {
            case 0: fm1_in.notes ^= 1u << ((r >> 8) % 27u); break;
            case 1: song.sel = (r >> 9) & 3u; break;
            case 2: song.octave = (int8_t)((int32_t)((r >> 10) % 7u) - 3); break;
            case 3: if (((r >> 11) & 63u) == 0u) transport_req = song.playing ? 2 : 1; break;
            case 4: if (((r >> 12) & 255u) == 0u) ui_message("SAVED"); break;
            default: break;
            }
            frame();
        }
        fm1_in.notes = 0; song.octave = 0; frames(10);
        check(1, "10000 frames of random use on Denpa's screen: every draw on the screen");
    }
    if (getenv("DENPA_ANIM")) {                     /* frames for an animation: playing, then falling asleep */
        char nm[40];
        uint32_t k;
        groove(); song.sel = 0; transport_req = 1; frames(60);
        for (k = 0; k < 48u; k++) { frames(4); snprintf(nm, sizeof nm, "anim-play-%02u", k); ppm(nm); }
        transport_req = 2; frames(4);
        for (k = 0; k < 900u; k++) frame();         /* ~14 s */
        for (k = 0; k < 30u; k++) { frames(8); snprintf(nm, sizeof nm, "anim-sleep-%02u", k); ppm(nm); }
    }
    printf("denpa: %d failed\n", fails);
    return fails != 0;
}
