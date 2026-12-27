/* RAC5 role
 * Symbol: func_13C9C8
 * Name: UpdateTakenPickup
 * Kind: descriptive
 * Subsystem: Skyboard / Pickups
 * Confidence: medium
 * Behavior: Per-frame update of a pickup that was taken. In the first 6.25
 *   frames it prepares the glow once more when the owner asks for it and keeps
 *   the pickup in the draw list, afterwards it hides the object. Until frame
 *   15.000001 it emits particles at the pickup. When one of three tests succeeds the
 *   pickup returns to state 1.
 * Evidence: func_13B3B0 builds and draws the two glow quads, func_13AE40
 *   enters an object in a list of 32, func_0FCD00 emits a burst of particles
 *   and func_13AF78 changes the state. LEVEL_22:0x113A30 selects this function
 *   by the state byte. What the three tests check is not established.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x13DC58
 */

/* LEVEL_23.REL:0x13DC58 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Owner {
    char pad[0x10C];
    unsigned char flag;
    char pad10D[3];
    char a[4];
    char b[4];
};
struct Obj {
    char pad0[0x30];
    char vec[1];
    char pad31[0x14];
    unsigned char kind;
    char pad45[0x12];
    struct Owner *owner;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};
extern unsigned char D_001DA930;
extern int D_00363440;
extern char D_00363048[];
extern void func_13B3B0(struct Obj *o);
extern void func_13AE40(struct Obj *o);
extern void func_0FCD00(int a, char *v, char *b);
extern int func_05BA28(char *p);
extern int func_17E6E8(int a, char *p, int c);
extern int func_17E778(int a);
extern void func_13AF78(struct Obj *o, int a, int b);

void func_13C9C8(struct Obj *o)
{
    struct Owner *ow = o->owner;
    o->timer = o->timer + 1.0f;
    if (o->timer < 6.25f) {
        if (ow->flag) {
            if (D_001DA930)
                func_13B3B0(o);
            ow->flag = 0;
        }
        func_13AE40(o);
    } else {
        o->flags |= 0x20;
    }
    if (o->timer < (18.0f / STEP))
        func_0FCD00(D_00363440, o->vec, D_00363048);
    if (func_05BA28(ow->a) || func_17E6E8(0, ow->b, 0) || func_17E778(0))
        func_13AF78(o, o->kind, 1);
}
