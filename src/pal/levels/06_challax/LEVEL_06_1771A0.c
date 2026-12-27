/* RAC5 role
 * Symbol: func_1771A0
 * Name: InitializeFourSlots
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes four slots and copies a default block before updating packed flags.
 * Evidence: The loop calls func_171690 and the mask changes D_00383658.w4.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x178538
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Blk {
    char b[0x1A0];
} Blk;

typedef struct Rec {
    int w0;
    unsigned w4;
    char pad[0x198];
} Rec;

typedef struct Slot {
    char b[0x250];
} Slot;

typedef struct Obj2 {
    char pad[0x190];
    float f190;
} Obj2;

typedef struct Mid {
    char pad[0x58];
    Obj2 *p58;
} Mid;

typedef struct Obj {
    char pad[0x5A4];
    Mid *p;
} Obj;

extern Slot D_00382D18[4];
extern Blk D_001F7250;
extern Rec D_00383658;
extern char D_001F7058[];

extern void func_171020(void);
extern void func_171408(void);
extern void func_171690(Slot *s);
extern void func_1D7DC0(Blk *b);
extern void func_17B560(void *p);
extern void func_170930(void);
extern void func_174B38(void);
extern float func_067C08(Obj *o);

void func_1771A0(void)
{
    Slot *s;

    func_171020();
    func_171408();
    s = D_00382D18;
    do {
        func_171690(s);
        s++;
    } while (s < D_00382D18 + 4);
    func_1D7DC0(&D_001F7250);
    *(Blk *)&D_00383658 = D_001F7250;
    D_00383658.w4 = ((D_00383658.w4 & 0x07FFFFFF) | 0xB8000000) & 0xFFFFFC3F;
    D_00383658.w4 |= 0x80;
    func_17B560(D_001F7058);
    func_170930();
    func_174B38();
}

/* RAC5 role
 * Symbol: func_1772F0
 * Name: ScaleByRatio
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Returns a weighted ratio relative to one.
 * Evidence: The divisor comes from func_067C08. The physical meaning of f190 is uncertain.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x178688
 */

float func_1772F0(Obj *o)
{
    Obj2 *q;
    float one;
    float r;

    one = 1.0f;
    q = o->p->p58;
    r = func_067C08(o);
    return ((0.026179941f * STEP) / r - one) * q->f190 + one;
}
