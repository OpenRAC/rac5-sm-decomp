/* RAC5 role
 * Symbol: func_06A9B0
 * Name: SetControlledPlayerObject
 * Kind: inferred
 * Subsystem: Player / Object switch
 * Confidence: medium
 * Behavior: Gives the global state block D_0023E540 a new controlled object.
 *   It ends the running state when there is one, clears four shared values,
 *   restarts the block, detaches the item from the previous object and saves
 *   the float at +0x96C in D_001FDA54. It then runs set-up specific to two
 *   object classes, clears a flag bit on the new object, attaches it and
 *   records it at +0x59C.
 * Evidence: The class keys 0x9B5CFBD6 and 0x86E8A1BF are the keys of
 *   ClankPlr and GiantClankPlayer in the class callback table. func_03A580,
 *   func_03A5C8, func_03A620 and func_03A720 forward one value to the same
 *   global block, and func_04A5B0 receives the block and the object. The
 *   meaning of the flag bit and of the saved float is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x06A9B0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x06A9B0 */
typedef struct Cls {
    char pad00[0x24];
    unsigned int key;
} Cls;

typedef struct Obj {
    char pad00[0x40];
    Cls *cls;
    char pad44[0x20];
    int flags;
} Obj;

typedef struct Link {
    char pad00[0x48];
    int w48;
} Link;

typedef struct World {
    char pad000[0x370];
    char sub370[0x22C];
    Link *link;
    char pad5A0[0xC];
    int w5AC;
    char pad5B0[0x96C - 0x5B0];
    float f96C;
} World;

extern World D_0023E540;
extern float D_001FDA54[1];

extern int func_0699B0(World *w);
extern void func_069870(World *w, int a);
extern void func_03A580(int a);
extern void func_03A5C8(int a);
extern void func_03A620(int a);
extern void func_03A720(int a);
extern int func_04C148(World *w, int a, float f);
extern void func_069E08(World *w, int a, int b, int c);
extern int func_08C178(int a, char *b);
extern void func_07D358(int a, int b, int c, int d, float f, float g);
extern int func_062368(void);
extern void func_153A30(float a, float b);
extern void func_03A648(World *w, int a);
extern void func_174240(Obj *o, int a);
extern void func_07CC80(int a);
extern void func_04A5B0(World *w, Obj *o);

void func_06A9B0(int a, Obj *o)
{
    World *w;
    float zero;
    unsigned int key;

    w = &D_0023E540;
    if (func_0699B0(w) != 0) {
        func_069870(w, 1);
    }
    zero = 0.0f;
    func_03A580(0);
    func_03A5C8(0);
    func_03A620(0);
    func_03A720(0);
    func_04C148(w, 0, zero);
    func_069E08(w, 0xFFFF, 0xFFFF, 0x34);
    func_08C178(w->link->w48, w->sub370);
    D_001FDA54[0] = w->f96C;
    key = o->cls->key;
    if (key == 0x9B5CFBD6) {
        if (w->w5AC != 0) {
            func_07D358(w->w5AC, 6, 0, 1, 0.25f, zero);
        }
        ((void (*)(World *w))func_062368)(w);
        func_153A30(0.2f, 0.25f);
    } else if (key == 0x86E8A1BF) {
        func_03A648(w, 0);
        func_174240(o, a);
    }
    func_07CC80(0);
    o->flags &= ~0x20;
    func_04A5B0(w, o);
    w->link = (Link *)o;
}
