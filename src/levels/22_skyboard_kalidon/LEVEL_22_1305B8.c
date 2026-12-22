/* RAC5 role
 * Symbol: func_1305B8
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
 * Evidence: func_105A18 and func_106578 read and store the best time of the
 *   current track, func_09FBD8 receives the rank and func_021E60 sets options
 *   0x78 and 0x79. The ranking compares the count, a flag and a float of each
 *   racer. The exact meaning of the two exits is still unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x1305B8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x1305B8 */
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

extern int D_00153C48;
extern Glob D_00182B30;
extern float D_001668A8;

extern int func_0AA7E0(int v);
extern void func_105968(unsigned int value);
extern int func_105A18(int a, int b);
extern int func_106578(int val, int x, int y);
extern int func_131690(Obj *o, unsigned char a, int b, float f);
extern void func_131308(Obj *o, unsigned char idx);
extern void func_12FE00(Obj *o, unsigned char a, int b);
extern void func_09FBD8(unsigned int value);
extern void func_130A68(void *o);
extern void func_130A30(void *o);
extern void func_021E60(int index, unsigned char value, unsigned char bit);
extern void func_105990(unsigned int value);

static __inline__ int IsFinished(St *s)
{
    return s->bAF;
}

static __inline__ void FinishRun(Obj *o, St *s)
{
    unsigned int best;

    func_105968(1);
    best = func_105A18(s->bB1, 0xFF);
    if (best == 0 || s->c9c < best) {
        func_106578(s->c9c, s->bB1, 0xFF);
    }
    func_131690(o, 2, 3, 60.0f);
}

void func_1305B8(Obj *o)
{
    St *s = o->st;
    Cfg *cfg = o->cfg;
    unsigned int i;
    unsigned int j;
    unsigned int n;
    unsigned int old;
    int flag;

    s->c9c++;
    func_0AA7E0(0x16);
    if (D_00153C48 != 0) {
        FinishRun(o, s);
        s->bAF = 1;
        D_00153C48 = 0;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (s->a40[i] != 0) {
            func_131308(o, i);
            if (s->a50[i] >= cfg->c && s->bAE == 0 && !IsFinished(s)) {
                if (i == s->bAD) {
                    FinishRun(o, s);
                } else {
                    func_105968(0);
                    func_12FE00(o, o->b45, 9);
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
        func_09FBD8(n);
    }
    s->c94 = n;
    func_130A68(o);
    if (s->bAF != 0 && s->bB0 != 0) {
        flag = 0;
        if ((unsigned char)(D_00182B30.e - 1) < 0x3F) {
            func_021E60(0x78, 0xFF, 2);
            flag = 1;
            D_00182B30.e = 0x40;
            func_105990(1);
        } else if ((unsigned char)(D_00182B30.c - 1) < 0x3F) {
            if ((float)s->c9c > D_001668A8) {
                D_00182B30.c = 0x80;
            } else {
                func_021E60(0x79, 0xFF, 4);
                flag = 1;
                D_00182B30.c = 0x40;
                func_105990(1);
            }
        }
        if (flag != 0) {
            if (s->bAE != 4) {
                func_131690(o, 4, 3, 60.0f);
            }
        } else {
            func_130A30(o);
        }
    }
}
