/* RAC5 role
 * Symbol: func_17D298
 * Name: UpdateSkyboardRun
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: medium
 * Behavior: Runs once per frame for a race with up to four racers. It counts
 *   the time, finishes the race when a racer's count reaches the target or
 *   when a global request is set, and stores a new best time when the player
 *   finishes. It then ranks the player against the other racers, reports a
 *   changed rank and, once the race is over, reads two buttons to choose
 *   between two exits.
 * Evidence: func_11FCC0 and func_120820 read and store the best time of the
 *   current track, func_0A8338 receives the rank and func_025228 sets options
 *   0x78 and 0x79. The ranking compares the count, a flag and a float of each
 *   racer. The exact meaning of the two exits is still unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x17D298; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x17D298 */
typedef struct St {
    char pad0[0x40];
    unsigned int a40[4];
    unsigned int a50[4];
    float f60[4];
    char pad70[0x20];
    unsigned char b90[4];
    unsigned int c94;
    char pad98[4];
    unsigned int c9c;
    char padA0[0xD];
    unsigned char bAD;
    unsigned char bAE;
    unsigned char bAF;
    unsigned char bB0;
    unsigned char bB1;
} St;

typedef struct Cfg {
    char pad0[0xC];
    unsigned char c;
} Cfg;

typedef struct Obj {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0xE];
    Cfg *cfg;
    St *st;
} Obj;

typedef struct Glob {
    char pad0[0xC];
    unsigned char c;
    unsigned char pad0d;
    unsigned char e;
} Glob;

extern int D_001C7CC8;
extern Glob D_001FE3B0;
extern float D_001DBE28;

extern int func_0B30D0(int v);
extern void func_11FC10(unsigned int value);
extern int func_11FCC0(int a, int b);
extern int func_120820(int val, int x, int y);
extern int func_17E370(Obj *o, unsigned char a, int b, float f);
extern void func_17DFE8(Obj *o, unsigned char idx);
extern void func_17CAE0(Obj *o, unsigned char a, int b);
extern void func_0A8338(unsigned int value);
extern void func_17D748(void *o);
extern void func_17D710(void *o);
extern void func_025228(int index, unsigned char value, unsigned char bit);
extern void func_11FC38(unsigned int value);

static __inline__ int IsFinished(St *s)
{
    return s->bAF;
}

static __inline__ void FinishRun(Obj *o, St *s)
{
    unsigned int best;

    func_11FC10(1);
    best = func_11FCC0(s->bB1, 0xFF);
    if (best == 0 || s->c9c < best) {
        func_120820(s->c9c, s->bB1, 0xFF);
    }
    func_17E370(o, 2, 3, 60.0f);
}

void func_17D298(Obj *o)
{
    St *s = o->st;
    Cfg *cfg = o->cfg;
    unsigned int i;
    unsigned int j;
    unsigned int n;
    unsigned int old;
    int flag;

    s->c9c++;
    func_0B30D0(0x16);
    if (D_001C7CC8 != 0) {
        FinishRun(o, s);
        s->bAF = 1;
        D_001C7CC8 = 0;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (s->a40[i] != 0) {
            func_17DFE8(o, i);
            if (s->a50[i] >= cfg->c && s->bAE == 0 && !IsFinished(s)) {
                if (i == s->bAD) {
                    FinishRun(o, s);
                } else {
                    func_11FC10(0);
                    func_17CAE0(o, o->b45, 9);
                }
                s->bAF = 1;
            }
        }
    }
    old = s->c94;
    n = 0;
    for (j = 0; j < 4; j++) {
        if (s->a40[j] != 0) {
            if (s->bAD != j && s->bAD < 4) {
                if (s->a50[s->bAD] < s->a50[j]) {
                    n++;
                } else if (!(s->a50[j] < s->a50[s->bAD])) {
                    if (s->b90[j] != 0) {
                        if (s->b90[s->bAD] == 0) {
                            n++;
                            continue;
                        }
                    } else if (s->b90[s->bAD] != 0) {
                        continue;
                    }
                    if (s->f60[s->bAD] < s->f60[j]) {
                        n++;
                    }
                }
            }
        }
    }
    if (old != n && s->bAF == 0) {
        func_0A8338(n);
    }
    s->c94 = n;
    func_17D748(o);
    if (s->bAF != 0 && s->bB0 != 0) {
        flag = 0;
        if ((unsigned char)(D_001FE3B0.e - 1) < 0x3F) {
            func_025228(0x78, 0xFF, 2);
            flag = 1;
            D_001FE3B0.e = 0x40;
            func_11FC38(1);
        } else if ((unsigned char)(D_001FE3B0.c - 1) < 0x3F) {
            if ((float)s->c9c > D_001DBE28) {
                D_001FE3B0.c = 0x80;
            } else {
                func_025228(0x79, 0xFF, 4);
                flag = 1;
                D_001FE3B0.c = 0x40;
                func_11FC38(1);
            }
        }
        if (flag != 0) {
            if (s->bAE != 4) {
                func_17E370(o, 4, 3, 60.0f);
            }
        } else {
            func_17D710(o);
        }
    }
}
