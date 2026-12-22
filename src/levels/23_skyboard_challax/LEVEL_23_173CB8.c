/* RAC5 role
 * Symbol: func_173CB8
 * Name: UpdateActiveAudioStream
 * Kind: descriptive
 * Subsystem: Audio / ATRAC streams
 * Confidence: medium
 * Behavior: After a countdown, picks the eligible stream record with the
 *   highest priority, keeping the current one on a tie, and switches to it
 *   when it differs. Fades the current stream to 0.4 while a second ATRAC
 *   instance exists and back to 1.0 afterwards, scales the global volume with
 *   a level below 0.99, and starts the stream again when it has stopped
 *   playing.
 * Evidence: func_173878 tests whether a record may play, and the priority is
 *   the byte at +0x14 of the record's description. func_1739F0 fades out the
 *   old stream, starts the new one and stores it in D_001DBB1C; func_173CA8
 *   reports the second instance handled by func_173B28. func_025820 calls
 *   SND_SetGlobalVolume. That the second instance carries voice is inferred
 *   from the voice volume call in func_173B28.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x173CB8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x173CB8 */
extern void SND_FadeATRACInstance__FP13ATRACInstanceff(void *, float, float);
extern int SND_IsATRACPlaying(char *a0) __asm__("SND_IsATRACPlaying__FP13ATRACInstance");

typedef struct Meta {
    char pad_00[0x14];
    unsigned char prio_14;
} Meta;

typedef struct Track {
    char pad_00[0x54];
    Meta *meta;
    char pad_58[0xC];
    unsigned int flags;
} Track;

typedef struct Stream {
    void *inst;
    char pad_04[9];
    unsigned char mix;
} Stream;

typedef struct Cur {
    char pad_00[0x58];
    Stream *stream;
} Cur;

typedef struct List {
    char pad_00[0xC];
    char *items;
    char pad_10[0x20];
    int count;
} List;

extern int D_001DBC28;
extern Cur *D_001DBB1C;

extern void func_173B28(void);
extern int func_173878(Track *t);
extern void func_1739F0(Cur *c);
extern int func_173CA8(void);
extern void func_025820(float f);

void func_173CB8(List *l)
{
    int best;
    Cur *cand;
    char *end;
    char *p;
    int k;
    float f;
    Stream *st;

    ((void (*)(List *l))func_173B28)(l);
    if (D_001DBC28 > 0) {
        D_001DBC28 = D_001DBC28 - 1;
        return;
    }
    best = -1;
    cand = 0;
    end = l->items + l->count * 0x80;
    for (p = l->items; p != end; p += 0x80) {
        if (!(((Track *)p)->flags & 1)) {
            continue;
        }
        if (func_173878((Track *)p) == 0) {
            continue;
        }
        k = ((Track *)p)->meta->prio_14;
        if (best < k || (k == best && cand == D_001DBB1C)) {
            best = k;
            cand = (Cur *)p;
        }
    }
    if (cand != D_001DBB1C) {
        func_1739F0(cand);
    }
    if (D_001DBB1C == 0) {
        return;
    }
    st = D_001DBB1C->stream;
    if (st->inst == 0) {
        return;
    }
    if (func_173CA8() != 0) {
        if (st->mix == 0) {
            SND_FadeATRACInstance__FP13ATRACInstanceff(st->inst, 1.0f, 0.4f);
            st->mix = 1;
        }
    } else {
        if (st->mix != 0) {
            SND_FadeATRACInstance__FP13ATRACInstanceff(st->inst, 1.0f, 1.0f);
            st->mix = 0;
        }
    }
    f = *(float *)((char *)st->inst + 0x68);
    if (f < 0.99f) {
        func_025820(f);
    }
    if (st->inst != 0) {
        if (SND_IsATRACPlaying((char *)st->inst) == 0) {
            func_1739F0(D_001DBB1C);
        }
    }
}
