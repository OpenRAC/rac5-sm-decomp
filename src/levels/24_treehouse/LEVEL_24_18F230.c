/* RAC5 role
 * Symbol: func_18F230
 * Name: SuckCannon::activate
 * Kind: recovered
 * Subsystem: Weapons / Suck Cannon
 * Confidence: high
 * Behavior: Activates the Suck Cannon. It clears the state and looks up the
 *   helper object of the player; without one it returns 0. It stores whether
 *   the weapon has an extra upgrade, clears its lists and counters, installs
 *   its update handler and sets flag 0x40000 of the object. It then refreshes
 *   the availability flags of the item part, prepares the animation request,
 *   computes the hold point and sends the view settings of the weapon to the
 *   player. Returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of SuckCannon. func_190AB8 finds or creates the object
 *   that belongs to a player, func_022400 gives the record of a gadget, here
 *   number 12, func_18FAD8 is the per-frame update, func_11BA10 transforms a
 *   point and func_064408 copies the settings. That the tested word is an
 *   upgrade is inferred.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x18F230; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x18F230 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0xF8];
    int wF8;
} Player;

typedef struct {
    char pad0[0x40];
    int w40;
} Rec;

typedef struct {
    int w0;
    int w4;
    int w8;
    int wC;
    int w10;
    int w14;
    int w18;
    int w1C;
    char x20[0x330 - 0x20];
    int w330;
    unsigned char b334;
} Child;

typedef struct {
    char pad0[0xDC];
    int wDC;
} Hook;

typedef struct {
    char pad0[0x48];
    Hook *hook;
    char pad4C[0x58 - 0x4C];
    Child *child;
    char pad5C[0x64 - 0x5C];
    unsigned int w64;
    char pad68[0x74 - 0x68];
    char rec74[1];
} Obj;

extern Player *D_001C5264[1];
extern char D_001E0308[];
extern char D_001D9C70[];
extern char D_001F42E8[];

extern int func_190AB8(Player *p);
extern int func_022400(int x, int y);
extern void func_0215B0(char *record, int kind, int id, int flag);
extern void func_072940(char *a, int b, int c, int d, char *e);
extern void func_11BA10(Vec3 *dst, Obj *mat, char *v);
extern void func_064408(Player *blk, char *first, char *second, int mode, float fx, float fy, float fz);
extern void func_18FAD8(Obj *o);

int func_18F230(Obj *o)
{
    Child *c = o->child;
    Vec3 tmp;

    c->w0 = 0;
    c->w8 = func_190AB8(D_001C5264[0]);
    if (c->w8 == 0)
        return 0;
    c->w0 = 0;
    c->w4 = 0;
    if (((Rec *)func_022400(0xC, D_001C5264[0]->wF8))->w40 != 0)
        c->w1C = 1;
    else
        c->w1C = 0;
    c->w10 = 0;
    c->w14 = 0;
    c->w18 = 0;
    c->b334 = 0;
    c->wC = 0;
    c->w330 = 0;
    o->hook->wDC = (int)func_18FAD8;
    o->w64 |= 0x40000;
    func_0215B0(o->rec74, 0xC, D_001C5264[0]->wF8, -1);
    func_072940(c->x20, 0, 0x44, 0x45, D_001E0308);
    func_11BA10(&tmp, o, D_001D9C70);
    func_064408(D_001C5264[0], D_001F42E8, D_001D9C70, 1, 0.6f, 0.4f, 10.0f);
    return 1;
}
