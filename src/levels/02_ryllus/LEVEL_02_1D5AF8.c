/* RAC5 role
 * Symbol: func_1D5AF8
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
 *   activate callback of SuckCannon. func_1D7380 finds or creates the object
 *   that belongs to a player, func_024F88 gives the record of a gadget, here
 *   number 12, func_1D63A0 is the per-frame update, func_12C1D8 transforms a
 *   point and func_06FE50 copies the settings. That the tested word is an
 *   upgrade is inferred.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D5AF8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1D5AF8 */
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

extern Player *D_002095A4[1];
extern char D_00224508[];
extern char D_0021DE68[];
extern char D_002406B0[];

extern int func_1D7380(Player *p);
extern int func_024F88(int x, int y);
extern void func_024198(char *record, int kind, int id, int flag);
extern void func_07EAC0(char *a, int b, int c, int d, char *e);
extern void func_12C1D8(Vec3 *dst, Obj *mat, char *v);
extern void func_06FE50(Player *blk, char *first, char *second, int mode, float fx, float fy, float fz);
extern void func_1D63A0(Obj *o);

int func_1D5AF8(Obj *o)
{
    Child *c = o->child;
    Vec3 tmp;

    c->w0 = 0;
    c->w8 = func_1D7380(D_002095A4[0]);
    if (c->w8 == 0)
        return 0;
    c->w0 = 0;
    c->w4 = 0;
    if (((Rec *)func_024F88(0xC, D_002095A4[0]->wF8))->w40 != 0)
        c->w1C = 1;
    else
        c->w1C = 0;
    c->w10 = 0;
    c->w14 = 0;
    c->w18 = 0;
    c->b334 = 0;
    c->wC = 0;
    c->w330 = 0;
    o->hook->wDC = (int)func_1D63A0;
    o->w64 |= 0x40000;
    func_024198(o->rec74, 0xC, D_002095A4[0]->wF8, -1);
    func_07EAC0(c->x20, 0, 0x44, 0x45, D_00224508);
    func_12C1D8(&tmp, o, D_0021DE68);
    func_06FE50(D_002095A4[0], D_002406B0, D_0021DE68, 1, 0.6f, 0.4f, 10.0f);
    return 1;
}
