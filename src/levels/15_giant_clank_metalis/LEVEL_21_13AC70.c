/* LEVEL_21:0x13AC70 -- copy of the LEVEL_01 source at 0x18D538
 * (src/levels/01_pokitaru/LEVEL_01_18D538.c), with this module's local names. */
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

extern int D_0015E310;
extern Cur *D_0015E204;

extern void func_13AAE0(List *l);
extern int func_13A830(Track *t);
extern void func_13A9A8(Cur *c);
extern int func_13AC60(void);
extern void func_021A78(float f);

void func_18D538(List *l)
{
    int best;
    Cur *cand;
    char *end;
    char *p;
    int k;
    float f;
    Stream *st;

    func_13AAE0(l);
    if (D_0015E310 > 0) {
        D_0015E310 = D_0015E310 - 1;
        return;
    }
    best = -1;
    cand = 0;
    end = l->items + l->count * 0x80;
    for (p = l->items; p != end; p += 0x80) {
        if (!(((Track *)p)->flags & 1)) {
            continue;
        }
        if (func_13A830((Track *)p) == 0) {
            continue;
        }
        k = ((Track *)p)->meta->prio_14;
        if (best < k || (k == best && cand == D_0015E204)) {
            best = k;
            cand = (Cur *)p;
        }
    }
    if (cand != D_0015E204) {
        func_13A9A8(cand);
    }
    if (D_0015E204 == 0) {
        return;
    }
    st = D_0015E204->stream;
    if (st->inst == 0) {
        return;
    }
    if (func_13AC60() != 0) {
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
        func_021A78(f);
    }
    if (st->inst != 0) {
        if (SND_IsATRACPlaying((char *)st->inst) == 0) {
            func_13A9A8(D_0015E204);
        }
    }
}
