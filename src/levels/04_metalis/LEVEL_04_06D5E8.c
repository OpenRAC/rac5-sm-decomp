/* RAC5 role
 * Symbol: func_06D5E8
 * Name: SetControlledPlayerObject
 * Kind: inferred
 * Subsystem: Player / Object switch
 * Confidence: medium
 * Behavior: Gives the global state block D_0024F950 a new controlled object.
 *   It ends the running state when there is one, clears four shared values,
 *   restarts the block, detaches the item from the previous object and saves
 *   the float at +0x96C in D_0020DF14. It then runs set-up specific to two
 *   object classes, clears a flag bit on the new object, attaches it and
 *   records it at +0x59C.
 * Evidence: The class keys 0x9B5CFBD6 and 0x86E8A1BF are the keys of
 *   ClankPlr and GiantClankPlayer in the class callback table. func_03D898,
 *   func_03D8E0, func_03D938 and func_03DA38 forward one value to the same
 *   global block, and func_04D8C8 receives the block and the object. The
 *   meaning of the flag bit and of the saved float is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x06D5E8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x06D5E8 */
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

extern World D_0024F950;
extern float D_0020DF14[1];

extern int func_06C5E8(World *w);
extern void func_06C4A8(World *w, int a);
extern void func_03D898(int a);
extern void func_03D8E0(int a);
extern void func_03D938(int a);
extern void func_03DA38(int a);
extern int func_04F460(World *w, int a, float f);
extern void func_06CA40(World *w, int a, int b, int c);
extern int func_08F0E8(int a, char *b);
extern void func_080188(int a, int b, int c, int d, float f, float g);
extern int func_064FF0(void);
extern void func_161678(float a, float b);
extern void func_03D960(World *w, int a);
extern void func_1422C0(void);
extern void func_07FAC8(int a);
extern void func_04D8C8(World *w, Obj *o);

void func_06D5E8(int a, Obj *o)
{
    World *w;
    float zero;
    unsigned int key;

    w = &D_0024F950;
    if (func_06C5E8(w) != 0) {
        func_06C4A8(w, 1);
    }
    zero = 0.0f;
    func_03D898(0);
    func_03D8E0(0);
    func_03D938(0);
    func_03DA38(0);
    func_04F460(w, 0, zero);
    func_06CA40(w, 0xFFFF, 0xFFFF, 0x34);
    func_08F0E8(w->link->w48, w->sub370);
    D_0020DF14[0] = w->f96C;
    key = o->cls->key;
    if (key == 0x9B5CFBD6) {
        if (w->w5AC != 0) {
            func_080188(w->w5AC, 6, 0, 1, 0.25f, zero);
        }
        ((void (*)(World *w))func_064FF0)(w);
        func_161678(0.2f, 0.25f);
    } else if (key == 0x86E8A1BF) {
        func_03D960(w, 0);
        ((void (*)(Obj *o, int a))func_1422C0)(o, a);
    }
    func_07FAC8(0);
    o->flags &= ~0x20;
    func_04D8C8(w, o);
    w->link = (Link *)o;
}
