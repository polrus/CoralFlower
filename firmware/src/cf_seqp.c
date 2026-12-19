/* SPDX-License-Identifier: GPL-3.0-only
 * CoralFlower: the sequencer playing (cf_seqd.c's patterns; the audio side). Included by cf_out.c after cf_seqd.c.
 *
 * PLAY on the SEQUENCER screens plays the pattern shown, round, or the song from the place picked, round. Its clock is
 * 96 ticks a beat from the tempo (MIDI clock in: 4 ticks a pulse); the metronome's beat 1 at its start.
 * A step sounds at its place in the bar (1/24 of a beat: 4 ticks; the drums at their steps, every second one late by
 * the pattern's SWING). HIGH on part 3, MID on part 2, LOW on part 1, each its own sound, as it plays it (its voice,
 * its glide: 0.8; before, CHORDS on HOME's part with a bass made of them, BASS, LAYER), DRUMS on part 4 (the DRUM
 * engine, a General MIDI note a lane). HOME's sound (part 0) is no track's. A muted track (sq_pat_t.mute, the pattern
 * playing's) is skipped.
 * A note the keys also hold is theirs to let go (cfp_holds), and theirs do not cut the
 * sequencer's (cf_play.c cfp_off asks sqp_holds).
 * Another pattern picked while one plays comes in at the next bar line (sqp.next; it waited for the pattern's end, and
 * did not seem to switch at all: the owner, 2026-10-19).
 * REC: a take into one track. From a stop, a bar of count-in (the click loud), then the pattern
 * from its first bar; while it plays, at once. What the keys play then (the chord model's changes; on DRUMS the drum
 * keys) goes into a queue with where it fell in the bar (sqp_rq); the UI takes it from there and writes the steps
 * (cf_sequi.c sq_rec_poll: one writer of the patterns, the UI). */

#define SQ_PPQN 96u
#define CF_PART_DRUM 4u
/* each lane's General MIDI note (the DRUM engine's map, eng_drum.c DRUM_GM; MIDI out on the drums' channel): kick,
 * snare, clap, closed hat, open hat, low / mid / high tom (43, 47, 50: the tom 4 below, 3 and 8 above its design),
 * rim, bell, crash. The toms share the engine's tom voice, the crash and the bell its bell voice (a hit cuts the
 * other's ring) */
static const uint8_t SQ_LANE_NOTE[SQ_NLANE] = {36, 38, 39, 42, 46, 43, 47, 50, 37, 56, 49};

static struct {
    uint8_t on, song;            /* playing; the song (else the one pattern, round) */
    uint8_t pat, slot, bar;      /* where (bar: in the pattern, 0 .. its length - 1: nbar round it) */
    uint32_t nbar;               /* bars since the pattern began (on and on while it plays round; 0 at a new one) */
    uint8_t sb[SQ_NTRK];         /* .. the bar each track plays in this one (sq_trk_bar, taken as the bar begins:
                                  * BARS turned while it plays counts from the next bar line) */
    uint32_t t, acc;             /* ticks into the bar; the clock's samples x bpm */
    uint8_t nu;                  /* the next place in the bar (1/24 of a beat) whose steps have not sounded yet */
    uint8_t nh;                  /* .. the drums' next step */
    uint8_t tn[SQ_NSYN], tnote[SQ_NSYN][6];   /* what each of HIGH, MID, LOW sounds */
    uint32_t left[SQ_NSYN];      /* .. the ticks it still lasts (it may run on over a bar line) */
    uint8_t lit[SQ_NTRK];        /* where in the bar (1/24 of a beat) each track sounded last (the screens' pollen),
                                  * 0xFF none */
    uint32_t lit_t[SQ_NTRK];     /* .. when (cf_now_ms) */
    uint32_t lane_t[SQ_NLANE];   /* each drum's last hit (cf_now_ms): its key's flash */
    uint16_t doff;               /* the drums whose MIDI note goes off at the next tick */
    cf_chord_t cm;               /* a pattern that follows the key: its steps' keys pressed again here (sq_resolve) */
    uint8_t tkey[SQ_NSYN];       /* each track's step sounding: its root key, 0xFF (the keys' lights) */
    uint16_t tbtns[SQ_NSYN];     /* .. its chord buttons */
    uint8_t dn, dnote[6], droot, dsingle, dser, dtrk;   /* the chord sounding for HOME's flower and name (0.5, the
                                  * owner: "то, что играется в секвенсоре я бы хотел, чтобы на главной отображалось на
                                  * цветочке"): MID's, or HIGH's or LOW's when MID is empty (its track: dtrk): notes,
                                  * root, single notes, + 1 a chord */
    uint16_t dmask;              /* .. its pitch classes over the root */
    uint8_t next;                /* the pattern that comes in when this one ends (SQ_NPAT + k: the song from place k),
                                  * 0xFF none */
    uint8_t rec;                 /* a take: its track, 0xFF none */
    uint8_t rlim;                /* .. from HOME: it ends by itself after this many bars, the pattern plays on (0: no
                                  * limit; the owner, 2026-10-19: "до второго REC, максимум 8 тактов") */
    uint8_t click;               /* the click loud (count-in, a take) */
    uint32_t cin;                /* count-in ticks left */
    uint32_t rserial;            /* the chord model's serial last seen in a take */
    uint8_t ropen;               /* a chord of the take still sounds (its off not sent yet) */
    uint32_t rheld;              /* .. the ticks it has sounded (its length: kind 2's dur) */
    uint8_t rage;                /* the last key down's age when it got here (ms: cf_ui.c, the main loop's delay) */
    uint32_t rback;              /* .. the open chord's start, put back by it (ticks): its length gets them too */
    uint8_t aon;                 /* bit t: track t's arpeggiator plays a chord of it (ARP on the track: sqp_arp_on) */
    uint8_t dsk[SQ_NLANE], dskb[SQ_NLANE], dskp[SQ_NLANE];   /* a drum struck in a take just before the step it is
                                  * written on: that step (+ 1), its bar and pattern, not struck again there */
} sqp = {.next = 0xFF, .rec = 0xFF};

/* a rhythm of the drum machine over the pattern playing (0.8, the owner, 2026-12-19: change the beat while recording
 * and playing, without a stop): PLAY in the drum machine while a pattern or the song plays. It plays instead of the
 * pattern's DRUMS (muted or not), on the pattern's clock, from its first bar at the next bar line; another one or off
 * comes in at a bar line too. Nothing is written: EDIT in the drum machine keeps it as a new pattern (cf_dmui.c). It
 * goes with the stop */
#define SQO_NONE 0xFFu                           /* r: none; q: off at the next bar line */
#define SQO_KEEP 0xFEu                           /* q: nothing changes */
static struct {
    uint8_t r, kit, swing;                       /* the rhythm over the pattern (SQO_NONE), its kit and SWING */
    uint8_t q, qkit, qswing;                     /* .. at the next bar line: another (SQO_NONE off, SQO_KEEP none) */
    uint32_t nbar;                               /* .. bars since it came in */
} sqo = {.r = SQO_NONE, .q = SQO_KEEP};
static uint32_t dm_mask(uint32_t r, uint32_t l, uint32_t b);   /* (cf_drum.c, after this) */
static uint32_t dm_rbars(uint32_t r);
static uint32_t dm_rlev(uint32_t r, uint32_t l);

/* the take's queue, ISR -> UI: a chord began (kind 1, its notes, rkey the root key that made it: 0xFF several roots
 * at once), it ended (2, dur: the ticks it sounded), a drum struck (3, lane in n, h the step it falls on: the nearest
 * as SWING plays them, the bar's step count: the next bar's first) */
#define SQR_N 32u
typedef struct {
    uint8_t kind, pat, bar, n, note[6], root, nb, bass[2], single, rkey, h;
    uint16_t mask, btns;
    uint32_t t, dur;
} sqr_ev_t;
static sqr_ev_t sqp_rq[SQR_N];
static volatile uint32_t sqp_rw;                 /* (the UI's read index: cf_sequi.c squ.rr) */
/* REC went down: the last chord begun since is the take's, on its first step, though the take begins later (on REC's
 * release, after a count-in, at a rhythm's bar line), and though it was let go before. A chord held from before stays
 * out (0.6.1, the owner: "аккорд после нажатия ... обязательно"; "A: попадает": let go early, it goes in as long as it
 * was held) */
static struct {
    uint8_t on;                  /* REC went down; no take has begun since */
    uint8_t n, open;             /* .. a chord begun since (e), still sounding */
    uint32_t ser;                /* .. the chord model's serial last seen */
    uint32_t rec_ms, t0, t1;     /* .. REC's moment, the chord's start and end (cf_now_ms) */
    uint32_t key_ms;             /* the last key down's moment (cf_now_ms, its age taken off) */
    sqr_ev_t e;
} sqp_pre;
/* a pattern comes in: the sounds made ready for it go on its parts now, before its first notes (cf_sound.c) */
static void cf_stage_in(uint32_t pat);

static void sqp_rpush(const sqr_ev_t *e)
{
    sqp_rq[sqp_rw % SQR_N] = *e;
    sqp_rw++;
}

static int sqp_holds(uint32_t part, uint32_t note)
{
    uint32_t i, t = SQ_TRK_OF(part);
    if (!sqp.on || t >= SQ_NSYN)
        return 0;
    {                                            /* (a track's arpeggiator: the notes it sounds) */
        const cfa_t *a = &cfa_sq[t];
        if (a->on && a->n) {
            if (a->cur == note)
                return 1;
            for (i = 0; i < a->sn; i++)
                if (a->son[i] && a->snote[i] == note)
                    return 1;
        }
    }
    for (i = 0; i < sqp.tn[t]; i++)
        if (sqp.tnote[t][i] == note)
            return 1;
    return 0;
}
static void sqp_off(uint32_t part, uint32_t note)
{
    /* (also the tracks' arpeggiators' notes: cf_arp.c) */
    if (cfp_holds(part, note))                   /* (the keys sound it too: theirs to let go) */
        return;
    trk_note_off(&trk[part], note);
    cfp_midi(0x80u, cfp_ch(part), note, 0);
}
static void sqp_trk_off(uint32_t t)              /* what track t sounds goes */
{
    uint32_t i, n = sqp.tn[t % SQ_NSYN];
    t %= SQ_NSYN;
    sqp.tn[t] = 0;                               /* (first: sqp_holds no longer counts them) */
    sqp.tkey[t] = 0xFF;
    sqp.tbtns[t] = 0;
    for (i = 0; i < n; i++)
        sqp_off(SQ_PART(t), sqp.tnote[t][i]);
}

static uint32_t sqp_bar_ticks(void) { return (uint32_t)cfm.beats * SQ_PPQN; }

/* drum l in kit k: the DRUM engine's eight knobs (SQ_KITS) on the engine's lane that plays it (eng_drum.c
 * DRUM_LANE_KNOBS), before its hit */
static void sqp_lane_kit(uint32_t l, uint32_t k, uint32_t lvl)   /* lvl: its level, 0..100 % */
{
    uint32_t i, el = drum_lane(SQ_LANE_NOTE[l % SQ_NLANE]);
    for (i = 0; i < 8u; i++)
        drum_lane_knobs[0][el][i] = (int16_t)SQ_KITS[k % SQ_NKIT].e[i];
    drum_lane_knobs[0][el][8] = SQ_KITS[k % SQ_NKIT].ds;   /* (a kit of the second engine: drum_synth.c) */
    drum_lane_att[0][el] = (uint8_t)(100u - (lvl < 100u ? lvl : 100u));
}

/* ARP on a track (HIGH, MID, LOW; the ARP button in its editor: the owner, 2026-10-19): its steps are played by an
 * arpeggiator of its own, cf_arp.c's, with the ARP page's settings (the strum too), on the beat; the chord stays the
 * step's, so ARP off plays it whole again. While the keys sound on its part they take over (two arpeggios of one chord
 * ran over each other in a take) */
static int sqp_arp_trk(const sq_pat_t *p, uint32_t tk) { return tk < SQ_NSYN && (p->arp >> tk) & 1u; }
static void sqp_arp_on(uint32_t tk, const sq_ev_t *e)
{
    cf_chord_out_t o = {0};
    uint32_t j, part = SQ_PART(tk);
    if (cfp_cp == part && (cfp.n || cfa_k.n))
        return;
    o.sounding = 1;
    o.n = (uint8_t)(e->n < CF_MAX_NOTES ? e->n : CF_MAX_NOTES);
    for (j = 0; j < o.n; j++)
        o.note[j] = e->note[j];
    o.root_pc = e->root;
    cfa_at = &cfa_sq[tk % SQ_NSYN];
    cfa.on = 1;
    cfa_chord(&o, o.n);
    cfa_at = &cfa_k;
    sqp.aon |= (uint8_t)(1u << tk);
}
static void sqp_arp_off(uint32_t tk)
{
    if (!((sqp.aon >> tk) & 1u))
        return;
    cfa_at = &cfa_sq[tk % SQ_NSYN];
    cfa_stop();
    cfa_at = &cfa_k;
    sqp.aon &= (uint8_t)~(1u << tk);
}
static void sqp_arp_tick(uint32_t n)             /* every audio block (cf_out.c): their steps, their strums */
{
    uint32_t i;
    for (i = 0; i < SQ_NSYN; i++) {
        cfa_at = &cfa_sq[i];
        cfa_tick(n);
    }
    cfa_at = &cfa_k;
}

/* the tick in the bar where the drums' step i sounds: every second one late by the pattern's SWING (up to half a
 * step) */
static uint32_t sqp_drum_tick(const sq_pat_t *p, uint32_t i)
{
    uint32_t bt = sqp_bar_ticks(), sd = sq_dsteps(), t = i * bt / sd;
    if (i & 1u)
        t += p->swing * (bt / sd) / 200u;
    return t;
}

static uint32_t sqp_dtick(const sq_pat_t *p, uint32_t i)   /* .. the rhythm over it: its SWING */
{
    uint32_t bt = sqp_bar_ticks(), sd = sq_dsteps(), t = i * bt / sd;
    if (sqo.r == SQO_NONE)
        return sqp_drum_tick(p, i);
    if (i & 1u)
        t += sqo.swing * (bt / sd) / 200u;
    return t;
}
static void sqp_ov_fire(uint32_t h)              /* the rhythm over the pattern at its step h */
{
    uint32_t l, b = sqo.nbar % dm_rbars(sqo.r), any = 0;
    for (l = 0; l < SQ_NLANE; l++)
        if ((dm_mask(sqo.r, l, b) >> h) & 1u) {
            sqp_lane_kit(l, sqo.kit, dm_rlev(sqo.r, l));
            trk_note_on(&trk[CF_PART_DRUM], SQ_LANE_NOTE[l], 100);
            cfp_midi(0x90u, cfp_ch(CF_PART_DRUM), SQ_LANE_NOTE[l], 100);
            sqp.doff |= (uint16_t)(1u << l);
            sqp.lane_t[l] = cf_now_ms;
            any = 1;
        }
    if (any) {
        sqp.lit[SQ_DRUMS] = (uint8_t)(h * (SQ_U / sq_dsteps()));
        sqp.lit_t[SQ_DRUMS] = cf_now_ms;
    }
}
static void sqo_bar(void)                        /* a bar line: what was asked for comes in */
{
    if (sqo.q == SQO_KEEP) {
        sqo.nbar++;
        return;
    }
    sqo.r = sqo.q;
    sqo.kit = sqo.qkit;
    sqo.swing = sqo.qswing;
    sqo.q = SQO_KEEP;
    sqo.nbar = 0;
}
static void sqo_queue(uint32_t r, uint32_t kit, uint32_t swing)   /* r over the pattern from the next bar line */
{
    if (!sqp.on)
        return;
    if (r == sqo.r) {                            /* (back to the one playing: it plays on) */
        sqo.q = SQO_KEEP;
        sqo.kit = (uint8_t)kit;
        sqo.swing = (uint8_t)swing;
        return;
    }
    sqo.q = (uint8_t)r;
    sqo.qkit = (uint8_t)kit;
    sqo.qswing = (uint8_t)swing;
}
static void sqo_off(void) { sqo.q = sqo.r == SQO_NONE ? SQO_KEEP : SQO_NONE; }   /* the pattern's own drums back */

/* the track HOME's flower shows: MID, or HIGH, or LOW, the first with steps */
static uint32_t sqp_flower_trk(const sq_pat_t *p)
{
    return sq_own(p, SQ_MID) ? SQ_MID : sq_own(p, SQ_HIGH) ? SQ_HIGH : SQ_LOW;
}

/* track tk at place u of the bar now (1/24 of a beat; the drums: their step h): what begins there sounds. A track
 * shorter than the pattern plays its own bars round (sq_trk_bar) */
static void sqp_fire(const sq_pat_t *p, uint32_t tk, uint32_t u)
{
    uint32_t i, b = sqp.sb[tk];
    if (tk == SQ_DRUMS) {
        uint32_t l, any = 0, h = u;
        for (l = 0; l < SQ_NLANE; l++)
            if ((p->hit[l][b] >> h) & 1u) {
                if (sqp.dsk[l] == h + 1u && sqp.dskb[l] == (uint8_t)sqp.nbar && sqp.dskp[l] == sqp.pat) {
                    sqp.dsk[l] = 0;              /* (struck by hand a moment ago, in the take: once is enough) */
                    continue;
                }
                sqp_lane_kit(l, p->dkit[l], p->dlev[l]);   /* (its kit, its level) */
                trk_note_on(&trk[CF_PART_DRUM], SQ_LANE_NOTE[l], 100);
                cfp_midi(0x90u, cfp_ch(CF_PART_DRUM), SQ_LANE_NOTE[l], 100);
                sqp.doff |= (uint16_t)(1u << l);
                sqp.lane_t[l] = cf_now_ms;
                any = 1;
            }
#ifdef CF_TRACE
        if (any)
            fprintf(stderr, "%6u seq %c bar %u (its %u) drums step %u:%s%s%s\n", (unsigned)cf_now_ms, 'A' + sqp.pat,
                    sqp.bar + 1u, (unsigned)b + 1u, (unsigned)h, (p->hit[0][b] >> h) & 1u ? " kick" : "",
                    (p->hit[1][b] >> h) & 1u ? " snare" : "", (p->hit[3][b] >> h) & 1u ? " hat" : "");
#endif
        if (any) {
            sqp.lit[tk] = (uint8_t)(h * (SQ_U / sq_dsteps()));
            sqp.lit_t[tk] = cf_now_ms;
        }
        return;
    }
    for (i = 0; i < p->nev; i++) {
        const sq_ev_t *e = &p->ev[i];
        sq_ev_t now;
        uint32_t off, j, part = SQ_PART(tk);
        if (e->trk != tk || e->bar != b || e->pos != u)
            continue;
        if (p->follow && sq_resolve(&sqp.cm, e, &cfc.cfg, &now))   /* (the key HOME has now) */
            e = &now;
        off = e->len * sqp_bar_ticks() / SQ_U;   /* (how long: it may run on into the bars after) */
#ifdef CF_TRACE
        fprintf(stderr, "%6u seq %c bar %u (its %u) %s at %u/24 len %u: %u notes, first %u\n", (unsigned)cf_now_ms,
                'A' + sqp.pat, sqp.bar + 1u, (unsigned)b + 1u, tk == SQ_HIGH ? "high" : tk == SQ_MID ? "mid" : "low",
                (unsigned)u, e->len, e->n, e->note[0]);
#endif
        sqp.lit[tk] = (uint8_t)u;
        sqp.lit_t[tk] = cf_now_ms;
        if (tk == sqp_flower_trk(p)) {           /* (HOME shows it: cf_ui.c cf_feed_plant) */
            sqp.dn = e->n < 6u ? e->n : 6u;
            for (j = 0; j < sqp.dn; j++)
                sqp.dnote[j] = e->note[j];
            sqp.droot = e->root;
            sqp.dmask = e->mask;
            sqp.dsingle = !e->btns;
            sqp.dtrk = (uint8_t)tk;
            sqp.dser++;
        }
        if (sqp_arp_trk(p, tk)) {                /* (ARP on the track: its arpeggiator plays it) */
            sqp_trk_off(tk);
            sqp_arp_on(tk, e);
        } else if (trk[part].p[P_VOICE] == V_LEGATO) {
            /* a legato sound: the new note first, then the old one let go, so its own glide slides between them
             * (cf_edit.c's Glide page: a melody that slides in the sequencer too). MONO strikes every note and slides
             * anyway (voice.c); first it held a repeated note as one */
            uint8_t old[6], no = sqp.tn[tk], k;
            for (j = 0; j < no; j++)
                old[j] = sqp.tnote[tk][j];
            sqp.tn[tk] = 0;
            for (j = 0; j < e->n; j++) {
                sqp.tnote[tk][j] = e->note[j];
                if (!cfp_holds(part, e->note[j]))
                    cfp_on(part, e->note[j], cfp_cfg.vel);
            }
            sqp.tn[tk] = e->n;
            for (j = 0; j < no; j++) {
                for (k = 0; k < e->n && e->note[k] != old[j]; k++)
                    ;
                if (k == e->n)
                    sqp_off(part, old[j]);
            }
        } else {                                 /* (a step strikes again whole: a sequencer's stab) */
            sqp_trk_off(tk);
            for (j = 0; j < e->n; j++) {
                sqp.tnote[tk][j] = e->note[j];
                if (!cfp_holds(part, e->note[j]))
                    cfp_on(part, e->note[j], cfp_cfg.vel);
            }
            sqp.tn[tk] = e->n;
        }
        sqp.left[tk] = off;
        sqp.tkey[tk] = e->rootkey;
        sqp.tbtns[tk] = e->btns;
        return;
    }
}

/* the tick now: what ends goes, then what begins sounds */
static void sqp_now(void)
{
    const sq_pat_t *p = &sq_st.pat[sqp.pat % SQ_NPAT];
    uint32_t tk;
    if (!sqp.left[sqp.dtrk % SQ_NSYN])
        sqp.dn = 0;                              /* (its chord over, an arpeggio's too: HOME's flower lets go) */
    for (tk = 0; tk < SQ_NSYN; tk++) {
        if (!sqp.left[tk])
            sqp_arp_off(tk);                     /* (its step over: the arpeggio ends with it) */
        if (sqp.tn[tk] && !sqp.left[tk] && trk[SQ_PART(tk)].p[P_VOICE] != V_LEGATO)
            sqp_trk_off(tk);                     /* (a legato sound: at the end of this tick, after what begins in it,
                                                  * so a note that meets the next slides into it) */
        if ((p->mute >> tk) & 1u) {              /* a track muted while it sounds: it goes now (the pattern
                                                  * playing's mutes: another pattern's come in with it) */
            sqp_arp_off(tk);
            if (sqp.tn[tk])
                sqp_trk_off(tk);
        }
    }
    if (sq_empty(p)) {
        for (tk = 0; tk < SQ_NSYN; tk++)
            if (sqp.tn[tk] && !sqp.left[tk])
                sqp_trk_off(tk);
        return;
    }
    while (sqp.nu < SQ_U && sqp.t >= sqp.nu * sqp_bar_ticks() / SQ_U) {
        for (tk = 0; tk < SQ_NSYN; tk++)
            if (!((p->mute >> tk) & 1u))         /* (muted: its steps pass by) */
                sqp_fire(p, tk, sqp.nu);
        sqp.nu++;
    }
    while (sqp.nh < sq_dsteps() && sqp.t >= sqp_dtick(p, sqp.nh)) {   /* (the drums, swung) */
        if (sqo.r != SQO_NONE)
            sqp_ov_fire(sqp.nh);                 /* (a rhythm over the pattern: it, not the pattern's DRUMS) */
        else if (!((p->mute >> SQ_DRUMS) & 1u))
            sqp_fire(p, SQ_DRUMS, sqp.nh);
        sqp.nh++;
    }
    for (tk = 0; tk < SQ_NSYN; tk++)             /* (a legato track whose note ended and none began) */
        if (sqp.tn[tk] && !sqp.left[tk])
            sqp_trk_off(tk);
}

/* the next bar: the pattern's next, or the song's next pattern (an empty one passed over) */
static void sqp_bars(void)                       /* a bar begins: the bar each track plays in it */
{
    const sq_pat_t *p = &sq_st.pat[sqp.pat % SQ_NPAT];
    uint32_t k;
    for (k = 0; k < SQ_NTRK; k++)
        sqp.sb[k] = (uint8_t)sq_trk_bar(p, k, sqp.nbar);
}
static void sqp_rec_stop(void);
static void sqp_next_bar(void)
{
    const sq_pat_t *p = &sq_st.pat[sqp.pat % SQ_NPAT];
    uint32_t i, len;
    if (sqp.rec != 0xFFu && sqp.rlim && sqp.nbar + 1u >= sqp.rlim)   /* (a take from HOME: its bars are up; its last
                                                  * chord ends at this bar's end) */
        sqp_rec_stop();
    len = sq_len(p);
    sqo_bar();                                   /* (a rhythm over the pattern, or off: at the bar line) */
    sqp.t = 0;                                   /* (what sounds lasts on over the bar line: its own count) */
    sqp.nu = sqp.nh = 0;
    if (sqp.next == 0xFFu && (!sqp.song || !sq_st.song.n || sqp.nbar + 1u < len)) {   /* it goes on: alone, round and
                                                  * round (each track on its own length); in the song, to its end */
        sqp.nbar++;
        sqp.bar = (uint8_t)(sqp.nbar % len);
        sqp_bars();
        return;
    }
    sqp.nbar = 0;
    sqp.bar = 0;
    if (sqp.next != 0xFFu) {                     /* another pattern picked (the song: PLAY on it): it comes in now */
        if (sqp.next >= SQ_NPAT && sq_st.song.n) {
            sqp.song = 1;
            sqp.slot = (uint8_t)((sqp.next - SQ_NPAT) % sq_st.song.n);
            sqp.pat = sq_st.song.pat[sqp.slot] % SQ_NPAT;
        } else if (sqp.next < SQ_NPAT) {
            sqp.song = 0;
            sqp.pat = sqp.next;
        }
        sqp.next = 0xFF;
#ifdef CF_TRACE
        fprintf(stderr, "%6u seq comes in: %s%c\n", (unsigned)cf_now_ms, sqp.song ? "the song, " : "", 'A' + sqp.pat);
#endif
        cf_stage_in(sqp.pat);
        sqp_bars();
        return;
    }
    for (i = 0; i < sq_st.song.n; i++) {            /* (at most once round: a song of empty patterns stays put) */
        sqp.slot = (uint8_t)((sqp.slot + 1u) % sq_st.song.n);
        sqp.pat = sq_st.song.pat[sqp.slot] % SQ_NPAT;
        if (!sq_empty(&sq_st.pat[sqp.pat]))
            break;
    }
    cf_stage_in(sqp.pat);
    sqp_bars();
}

static void sqp_drum_offs(void)                  /* the drums' MIDI notes of the last tick go off */
{
    uint32_t l;
    for (l = 0; l < SQ_NLANE && sqp.doff; l++)
        if ((sqp.doff >> l) & 1u) {
            cfp_midi(0x80u, cfp_ch(CF_PART_DRUM), SQ_LANE_NOTE[l], 0);
            sqp.doff &= (uint16_t)~(1u << l);
        }
}
/* a take's chord begins: what the chord model sounds now (kind 1; the caller sets where) */
static void sqp_rec_chord(sqr_ev_t *e)
{
    const cf_chord_out_t *o = &cfc.out;
    uint32_t i;
    e->kind = 1;
    e->rkey = (uint8_t)(o->single && o->n > 1u ? 0xFFu : cfc.nroots ? cfc.root_key[cfc.nroots - 1u] : 0xFFu);
    /* (the root key the chord model built it on: the last one down; a take read the lowest held when the UI got
     * there, and a legato change wrote the chord before) */
    e->n = (uint8_t)(o->n > 6u ? 6u : o->n);
    for (i = 0; i < e->n; i++)
        e->note[i] = o->note[o->n - e->n + i];
    e->root = o->root_pc;
    e->mask = (uint16_t)(o->mask & 0xFFFu);
    e->single = o->single;
    e->btns = o->buttons;
    e->nb = 0;
}
/* a take on a synth track: the chord model changed (the serial): what sounded ends here, what sounds now begins */
static void sqp_rec_watch(void)
{
    const cf_chord_out_t *o = &cfc.out;
    sqr_ev_t e;
    uint32_t back;
    if (sqp.rec == 0xFFu || sqp.rec == SQ_DRUMS || o->serial == sqp.rserial)
        return;
    sqp.rserial = o->serial;
    if (sqp.cin >= SQ_PPQN / 4u)                 /* (the count-in: only its last sixteenth counts, as the first step;
                                                  * a chord begun before it, since REC went down: sqp_pre) */
        return;
    back = sqp.rage * SQ_PPQN * cfm.bpm / 60000u;   /* (the key's age: where in the bar it was played) */
    sqp.rage = 0;
    e.pat = sqp.pat;
    e.bar = sqp.sb[sqp.rec % SQ_NTRK];           /* (the take's track's own bar) */
    e.t = sqp.cin ? 0u : sqp.t > back ? sqp.t - back : 0u;
    if (sqp.ropen) {
        e.kind = 2;
        e.dur = sqp.rheld + sqp.rback > back ? sqp.rheld + sqp.rback - back : 1u;
        sqp_rpush(&e);
        sqp.ropen = 0;
    }
    if (!o->sounding || !o->n)
        return;
    sqp.rback = sqp.cin ? 0u : back;
    sqp_rec_chord(&e);
    sqp.rheld = 0;
    sqp_rpush(&e);
    sqp.ropen = 1;
}

/* REC went down (age: ms ago, as the scan saw it; the UI's frame lets it through later than the keys, so a chord
 * struck after it can be here first): a chord sounding that began after that moment is the take's already */
static void sqp_rec_down(uint32_t age)
{
    const cf_chord_out_t *o = &cfc.out;
    sqp_pre.on = 1;
    sqp_pre.n = sqp_pre.open = 0;
    sqp_pre.ser = o->serial;
    sqp_pre.rec_ms = cf_now_ms - age;
    if (o->sounding && o->n && (int32_t)(sqp_pre.key_ms - sqp_pre.rec_ms) >= 0) {
        sqp_rec_chord(&sqp_pre.e);
        sqp_pre.n = sqp_pre.open = 1;
        sqp_pre.t0 = sqp_pre.key_ms;
    }
}
/* every audio block, till the take begins: the last chord begun since REC went down */
static void sqp_pre_watch(void)
{
    const cf_chord_out_t *o = &cfc.out;
    if (!sqp_pre.on || o->serial == sqp_pre.ser)
        return;
    sqp_pre.ser = o->serial;
    if (sqp_pre.open) {                          /* (the one before ends here) */
        sqp_pre.open = 0;
        sqp_pre.t1 = cf_now_ms;
    }
    if (!o->sounding || !o->n)
        return;
    sqp_rec_chord(&sqp_pre.e);
    sqp_pre.n = sqp_pre.open = 1;
    sqp_pre.t0 = (int32_t)(sqp_pre.key_ms - sqp_pre.rec_ms) >= 0 ? sqp_pre.key_ms : sqp_pre.rec_ms;
}
/* the take begins (its count-in's last sixteenth, or at once): that chord on its first step. Still sounding, it lasts
 * from there as one struck in the take; let go, as long as it was held */
static void sqp_pre_flush(void)
{
    sqr_ev_t e;
    sqp_pre.on = 0;
    if (!sqp_pre.n || sqp.rec == SQ_DRUMS)
        return;
    sqp_pre.n = 0;
    e = sqp_pre.e;
    e.pat = sqp.pat;
    e.bar = sqp.sb[sqp.rec % SQ_NTRK];
    e.t = sqp.cin ? 0u : sqp.t;
    sqp_rpush(&e);
    sqp.rage = 0;                                /* (its key's age: not the next change's) */
    if (sqp_pre.open) {
        sqp.rserial = cfc.out.serial;
        sqp.rheld = sqp.rback = 0;
        sqp.ropen = 1;
        return;
    }
    e.kind = 2;
    e.dur = sqp_pre.t1 - sqp_pre.t0;
    e.dur = (e.dur < 30000u ? e.dur : 30000u) * SQ_PPQN * (cfx_in.active ? cfx_in.bpm : cfm.bpm) / 60000u;
    if (!e.dur)
        e.dur = 1;
    sqp_rpush(&e);
}
static void sqp_tick1(void)
{
    uint32_t i;
    if (sqp.ropen)
        sqp.rheld++;
    sqp_drum_offs();
    for (i = 0; i < SQ_NSYN; i++)                /* (what sounds: a tick less to last) */
        if (sqp.left[i])
            sqp.left[i]--;
    if (sqp.cin) {                               /* the count-in: the click alone, then the pattern from its top */
        if (--sqp.cin == 0u) {
            cfm_restart();
            sqp.t = 0;
            sqp_now();
        }
        return;
    }
    if (++sqp.t >= sqp_bar_ticks())
        sqp_next_bar();
    sqp_now();
}

static void sqp_stop(void)
{
    if (!sqp.on)
        return;
    {
        uint32_t t;
        for (t = 0; t < SQ_NSYN; t++) {
            sqp_trk_off(t);
            sqp_arp_off(t);
        }
    }
    sqp_drum_offs();
    sqp.on = 0;
    sqo.r = SQO_NONE;                            /* (a rhythm over it goes with it) */
    sqo.q = SQO_KEEP;
    sqp.click = 0;
    sqp.cin = 0;
    sqp.next = 0xFF;
    if (sqp.rec != 0xFFu && sqp.ropen) {         /* (the take's last chord ends with the stop) */
        sqr_ev_t e;
        e.kind = 2;
        e.pat = sqp.pat;
        e.bar = sqp.sb[sqp.rec % SQ_NTRK];
        e.t = sqp.t;
        e.dur = sqp.rheld + sqp.rback;
        sqp_rpush(&e);
    }
    sqp.ropen = 0;
    sqp.rec = 0xFF;
    sqp.rlim = 0;
    cfm.running = 0;
}
/* PLAY: pattern pat round, or (pat SQ_NPAT) the song from place slot; cin: after a bar of count-in. sqp_setup: all
 * but the beat (a rhythm's take, cf_drum.c dmp_take_over, keeps the beat where it is) */
static void dmp_stop(void);
static void sqp_setup(uint32_t pat, uint32_t slot)
{
    uint32_t i;
    sqp_stop();
    dmp_stop();                                  /* (one thing plays: a rhythm of the drum machine stops) */
    sqp.song = pat >= SQ_NPAT;
    sqp.slot = (uint8_t)(sqp.song && sq_st.song.n ? slot % sq_st.song.n : 0u);
    sqp.pat = (uint8_t)(sqp.song ? sq_st.song.pat[sqp.slot] % SQ_NPAT : pat);
    for (i = 0; sqp.song && i < sq_st.song.n && sq_empty(&sq_st.pat[sqp.pat]); i++) {   /* (an empty one passed over,
                                                  * as the song goes on: it played a silent bar first) */
        sqp.slot = (uint8_t)((sqp.slot + 1u) % sq_st.song.n);
        sqp.pat = sq_st.song.pat[sqp.slot] % SQ_NPAT;
    }
    for (i = 0; i < SQ_NLANE; i++)
        sqp.dsk[i] = 0;
    sqp.bar = 0;
    sqp.nbar = 0;
    cf_stage_in(sqp.pat);
    sqp_bars();
    sqp.t = 0;
    sqp.acc = 0;
    sqp.nu = sqp.nh = 0;
    for (i = 0; i < SQ_NTRK; i++)
        sqp.lit[i] = 0xFFu;
    for (i = 0; i < SQ_NSYN; i++) {
        sqp.tkey[i] = 0xFF;
        sqp.tbtns[i] = 0;
    }
    sqp.dn = 0;
    sqp.on = 1;
}
static void sqp_begin(uint32_t pat, uint32_t slot, int cin)
{
    sqp_setup(pat, slot);
    cfm_restart();
    cfm.running = 1;
    if (cin && sq_cin_bars)                      /* (GLO > Record COUNT-IN: none, one bar or two) */
        sqp.cin = sqp_bar_ticks() * sq_cin_bars;
    else
        sqp_now();
}
static void sqp_start(uint32_t pat, uint32_t slot) { sqp_begin(pat, slot, 0); }

/* every audio block */
static void sqp_tick(uint32_t n, uint32_t pulses)
{
    uint32_t k;
    if (!sqp.on)
        return;
    if (sqp_pre.on && sqp.rec != 0xFFu && sqp.cin < SQ_PPQN / 4u)
        sqp_pre_flush();
    sqp_rec_watch();
    if (cfx_in.active) {
        for (k = 0; k < pulses * (SQ_PPQN / 24u); k++)
            sqp_tick1();
        return;
    }
    sqp.acc += n * cfm.bpm * SQ_PPQN;
    if (sqp.acc < FS * 60u)
        return;
    sqp.acc -= FS * 60u;
    sqp_tick1();
}

/* PLAY on another pattern than the one playing (or the song): it comes in when this one ends */
static void sqp_queue(uint32_t pat, uint32_t slot)
{
    if (!sqp.on) {
        sqp_start(pat, slot);
        return;
    }
    sqp.next = (uint8_t)(pat >= SQ_NPAT ? SQ_NPAT + slot % SQ_SONG : pat);
    if ((pat < SQ_NPAT && !sqp.song && pat == sqp.pat) || (pat >= SQ_NPAT && sqp.song))
        sqp.next = 0xFF;                         /* (back to the one playing, or to the song playing: it plays on) */
}
/* REC: a take into track trk of pattern pat. Playing that pattern: at once; else from its top after a bar of
 * count-in */
static void sqp_rec_set(uint32_t trk);
static void sqp_rec_start(uint32_t pat, uint32_t trk)
{
#ifdef CF_TRACE
    fprintf(stderr, "%6u take start: pattern %c, its count-in now\n", (unsigned)cf_now_ms, (char)('A' + pat % SQ_NPAT));
#endif
    if (!sqp.on || sqp.song || sqp.pat != pat)
        sqp_begin(pat, 0, 1);
    sqp_rec_set(trk);
}
static void sqp_rec_set(uint32_t trk)            /* (the take's track; the pattern plays) */
{
    sqp.rec = (uint8_t)trk;
    sqp.click = 1;
    sqp.rserial = cfc.out.serial;                /* (what the keys hold already is not the take's) */
    sqp.ropen = 0;
}
static void sqp_rec_stop(void)                   /* REC again: the take ends, the pattern plays on */
{
    if (sqp.ropen) {
        sqr_ev_t e;
        e.kind = 2;
        e.pat = sqp.pat;
        e.bar = sqp.sb[sqp.rec % SQ_NTRK];
        e.t = sqp.t;
        e.dur = sqp.rheld + sqp.rback;
        sqp_rpush(&e);
        sqp.ropen = 0;
    }
    sqp.rec = 0xFF;
    sqp.rlim = 0;
    sqp.click = 0;
}

/* a drum heard at once (the DRUMS screen: a drum picked, a step set); in a take on DRUMS, a hit there too */
static void sqp_audition(uint32_t lane, uint32_t kit)   /* kit: the drum's, its level 0..100 % above it (bits 8-15) */
{
    sqp_lane_kit(lane, kit & 0xFFu, (kit >> 8) & 0xFFu);
    sqp.lane_t[lane % SQ_NLANE] = cf_now_ms;
    if (sqp.rec == SQ_DRUMS && sqp.on && sqp.cin < SQ_PPQN / 4u) {   /* (the take: where it fell; in the count-in's last
                                                                       * sixteenth, the first step) */
        const sq_pat_t *p = &sq_st.pat[sqp.pat % SQ_NPAT];
        sqr_ev_t e;
        uint32_t sd = sq_dsteps(), h, bd = 0xFFFFFFFFu, l = lane % SQ_NLANE;
        e.kind = 3;
        e.n = (uint8_t)l;
        e.pat = sqp.pat;
        e.bar = sqp.sb[SQ_DRUMS];
        e.t = sqp.cin ? 0u : sqp.t;
        e.h = 0;
        for (h = 0; h <= sd; h++) {              /* (the nearest step as it plays: SWING's late ones late) */
            uint32_t th = h < sd ? sqp_drum_tick(p, h) : sqp_bar_ticks(), d = th > e.t ? th - e.t : e.t - th;
            if (d < bd) {
                bd = d;
                e.h = (uint8_t)h;
            }
        }
        if (e.h >= sqp.nh) {                     /* (a step still to come: it is not struck again there) */
            sqp.dsk[l] = (uint8_t)(e.h < sd ? e.h + 1u : 1u);
            sqp.dskb[l] = (uint8_t)(sqp.nbar + (e.h < sd ? 0u : 1u));   /* (the bar: nbar's low byte) */
            sqp.dskp[l] = sqp.pat;
        }
        sqp_rpush(&e);
        cfp_midi(0x90u, cfp_ch(CF_PART_DRUM), SQ_LANE_NOTE[lane % SQ_NLANE], 100);
        sqp.doff |= (uint16_t)(1u << (lane % SQ_NLANE));
    }
    trk_note_on(&trk[CF_PART_DRUM], SQ_LANE_NOTE[lane % SQ_NLANE], 100);
}
