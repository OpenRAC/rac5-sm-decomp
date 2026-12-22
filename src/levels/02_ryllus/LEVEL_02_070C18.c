/* RAC5 role
 * Symbol: func_070C18
 * Name: SetControlledPlayerObject
 * Kind: inferred
 * Subsystem: Player / Object switch
 * Confidence: medium
 * Behavior: Gives the global state block D_0024C650 a new controlled object.
 *   It ends the running state when there is one, clears four shared values,
 *   restarts the block, detaches the item from the previous object and saves
 *   the float at +0x96C in D_00209A14. It then runs set-up specific to two
 *   object classes, clears a flag bit on the new object, attaches it and
 *   records it at +0x59C.
 * Evidence: The class keys 0x9B5CFBD6 and 0x86E8A1BF are the keys of
 *   ClankPlr and GiantClankPlayer in the class callback table. func_040DB0,
 *   func_040DF8, func_040E50 and func_040F50 forward one value to the same
 *   global block, and func_050E30 receives the block and the object. The
 *   meaning of the flag bit and of the saved float is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x070C18; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x070C18 */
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

extern World D_0024C650;
extern float D_00209A14[1];

extern int func_06FC18(World *w);
extern void func_06FAD8(World *w, int a);
extern void func_040DB0(int a);
extern void func_040DF8(int a);
extern void func_040E50(int a);
extern void func_040F50(int a);
extern int func_0529C8(World *w, int a, float f);
extern void func_070070(World *w, int a, int b, int c);
extern int func_0926D8(int a, char *b);
extern void func_0835F8(int a, int b, int c, int d, float f, float g);
extern int func_068558(void);
extern void func_15B7A0(float a, float b);
extern void func_040E78(World *w, int a);
extern void func_13C228(void);
extern void func_082F38(int a);
extern void func_050E30(World *w, Obj *o);

void func_070C18(int a, Obj *o)
{
    World *w;
    float zero;
    unsigned int key;

    w = &D_0024C650;
    if (func_06FC18(w) != 0) {
        func_06FAD8(w, 1);
    }
    zero = 0.0f;
    func_040DB0(0);
    func_040DF8(0);
    func_040E50(0);
    func_040F50(0);
    func_0529C8(w, 0, zero);
    func_070070(w, 0xFFFF, 0xFFFF, 0x34);
    func_0926D8(w->link->w48, w->sub370);
    D_00209A14[0] = w->f96C;
    key = o->cls->key;
    if (key == 0x9B5CFBD6) {
        if (w->w5AC != 0) {
            func_0835F8(w->w5AC, 6, 0, 1, 0.25f, zero);
        }
        ((void (*)(World *w))func_068558)(w);
        func_15B7A0(0.2f, 0.25f);
    } else if (key == 0x86E8A1BF) {
        func_040E78(w, 0);
        ((void (*)(Obj *o, int a))func_13C228)(o, a);
    }
    func_082F38(0);
    o->flags &= ~0x20;
    func_050E30(w, o);
    w->link = (Link *)o;
}
