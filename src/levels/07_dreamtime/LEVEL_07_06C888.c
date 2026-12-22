/* RAC5 role
 * Symbol: func_06C888
 * Name: SetControlledPlayerObject
 * Kind: inferred
 * Subsystem: Player / Object switch
 * Confidence: medium
 * Behavior: Gives the global state block D_0024AA40 a new controlled object.
 *   It ends the running state when there is one, clears four shared values,
 *   restarts the block, detaches the item from the previous object and saves
 *   the float at +0x96C in D_00208D54. It then runs set-up specific to two
 *   object classes, clears a flag bit on the new object, attaches it and
 *   records it at +0x59C.
 * Evidence: The class keys 0x9B5CFBD6 and 0x86E8A1BF are the keys of
 *   ClankPlr and GiantClankPlayer in the class callback table. func_03C448,
 *   func_03C490, func_03C4E8 and func_03C5E8 forward one value to the same
 *   global block, and func_04C4D8 receives the block and the object. The
 *   meaning of the flag bit and of the saved float is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x06C888; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x06C888 */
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

extern World D_0024AA40;
extern float D_00208D54[1];

extern int func_06B888(World *w);
extern void func_06B748(World *w, int a);
extern void func_03C448(int a);
extern void func_03C490(int a);
extern void func_03C4E8(int a);
extern void func_03C5E8(int a);
extern int func_04E070(World *w, int a, float f);
extern void func_06BCE0(World *w, int a, int b, int c);
extern int func_08DE78(int a, char *b);
extern void func_07EE90(int a, int b, int c, int d, float f, float g);
extern int func_064290(void);
extern void func_158250(float a, float b);
extern void func_03C510(World *w, int a);
extern void func_138E80(void);
extern void func_07E7D0(int a);
extern void func_04C4D8(World *w, Obj *o);

void func_06C888(int a, Obj *o)
{
    World *w;
    float zero;
    unsigned int key;

    w = &D_0024AA40;
    if (func_06B888(w) != 0) {
        func_06B748(w, 1);
    }
    zero = 0.0f;
    func_03C448(0);
    func_03C490(0);
    func_03C4E8(0);
    func_03C5E8(0);
    func_04E070(w, 0, zero);
    func_06BCE0(w, 0xFFFF, 0xFFFF, 0x34);
    func_08DE78(w->link->w48, w->sub370);
    D_00208D54[0] = w->f96C;
    key = o->cls->key;
    if (key == 0x9B5CFBD6) {
        if (w->w5AC != 0) {
            func_07EE90(w->w5AC, 6, 0, 1, 0.25f, zero);
        }
        ((void (*)(World *w))func_064290)(w);
        func_158250(0.2f, 0.25f);
    } else if (key == 0x86E8A1BF) {
        func_03C510(w, 0);
        ((void (*)(Obj *o, int a))func_138E80)(o, a);
    }
    func_07E7D0(0);
    o->flags &= ~0x20;
    func_04C4D8(w, o);
    w->link = (Link *)o;
}
