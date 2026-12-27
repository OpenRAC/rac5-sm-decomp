/* RAC5 role
 * Symbol: func_1A6B20
 * Name: DrawMootatorTrails
 * Kind: descriptive
 * Subsystem: Weapons / Mootator
 * Confidence: medium
 * Behavior: Draws the two trails of the Mootator beam between the stored
 *   start and end points. The first call starts both trails, a narrow and a
 *   wide one, with the colors of the upgrade level. Later calls mark every
 *   third frame the end of each trail with one short beam. The length of the
 *   beam is passed but not read.
 * Evidence: func_025468 tests the level of gadget 13 of the owner and
 *   selects the colors in D_0023AE50 and D_0023AE58. func_1E4578 starts a beam
 *   of steps between two points, func_1E47A8 reads the position of a trail and
 *   func_1E2AD8 adds a beam effect. LEVEL_01:0x1944A0 calls this function with
 *   the length after it has set the two points.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1A7FC8
 */

/* LEVEL_07.REL:0x1A7FC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Owner {
    char pad_00[0xF8];
    int kind;
} Owner;

typedef struct Fx {
    Owner *owner;
    char pad_04[0x0C];
    char a10[0x10];
    char a20[0x20];
    char a40[0x0D];
    unsigned char ready;
    char pad_4E[0x3A];
    char a88[0x10];
    char a98[0x38];
    char aD0[0x5C];
    char a12C[0x20];
} Fx;

typedef struct Actor {
    char pad_00[0x10];
    char pos[0x48];
    Fx *fx;
} Actor;

extern int D_0021D398;
extern int D_0021D394;
extern int D_0021D38C;
extern unsigned int D_002082B8;
extern int D_0023AE50[];
extern int D_0023AE58[];
extern float D_0022CB88[3];

extern int func_025468(int a, int b);
extern void func_1E4578(void * p0, int c, void * p1, void * p2, void * p3, void * p4, int d, float a, int e, float b, void * p5);
extern void func_1E47A8(void *src, void *dst);
extern void func_1E2AD8(int g, void * p0, void * p1, float a, float b, float c, float d, float e, float f, int h);

void func_1A6B20(Actor *actor, float length)
{
    Fx *fx;
    int idx;
    float neg[3];
    char tmp[16];
    float *np;
    char *tp;

    fx = actor->fx;
    idx = func_025468(0xD, fx->owner->kind);
    if (fx->ready == 0) {
        func_1E4578(fx->aD0, D_0021D398, fx->a10, fx->a20, actor->pos, fx->a40, D_0023AE50[idx], 0.06f, D_0021D394, 3.0f, fx->a88);
        func_1E4578(fx->a12C, D_0021D398, fx->a10, fx->a20, actor->pos, fx->a40, D_0023AE58[idx], 0.2f, D_0021D394, 3.0f, fx->a98);
        fx->ready = 1;
    } else if ((D_002082B8 % 3) == 0) {
        np = neg;
        tp = tmp;
        np[0] = -D_0022CB88[0];
        np[1] = -D_0022CB88[1];
        np[2] = -D_0022CB88[2];
        func_1E47A8(fx->aD0, tp);
        func_1E2AD8(D_0021D38C, tp, np, 0.0f, 0.36f, 0.3f, (5.0000996589660645f / STEP), (5.0000996589660645f / STEP), 0.0f, D_0023AE50[idx]);
        func_1E47A8(fx->a12C, tp);
        func_1E2AD8(D_0021D38C, tp, np, 0.0f, 0.36f, 0.3f, (5.0000996589660645f / STEP), (5.0000996589660645f / STEP), 0.0f, D_0023AE58[idx]);
    }
}
