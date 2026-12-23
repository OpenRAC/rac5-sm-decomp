/* RAC5 role
 * Symbol: func_1CAE50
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
 *   activate callback of SuckCannon. func_1CC6D8 finds or creates the object
 *   that belongs to a player, func_024BF0 gives the record of a gadget, here
 *   number 12, func_1CB6F8 is the per-frame update, func_128E80 transforms a
 *   point and func_06BAC0 copies the settings. That the tested word is an
 *   upgrade is inferred.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1CAE50; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1CAE50 */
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

extern Player *D_002088E4[1];
extern char D_00224288[];
extern char D_0021DAA0[];
extern char D_0023E3B0[];

extern int func_1CC6D8(Player *p);
extern int func_024BF0(int x, int y);
extern void func_023C98(char *record, int kind, int id, int flag);
extern void func_07A3C8(char *a, int b, int c, int d, char *e);
extern void func_128E80(Vec3 *dst, Obj *mat, char *v);
extern void func_06BAC0(Player *blk, char *first, char *second, int mode, float fx, float fy, float fz);
extern void func_1CB6F8(Obj *o);

int func_1CAE50(Obj *o)
{
    Child *c = o->child;
    Vec3 tmp;

    c->w0 = 0;
    c->w8 = func_1CC6D8(D_002088E4[0]);
    if (c->w8 == 0)
        return 0;
    c->w0 = 0;
    c->w4 = 0;
    if (((Rec *)func_024BF0(0xC, D_002088E4[0]->wF8))->w40 != 0)
        c->w1C = 1;
    else
        c->w1C = 0;
    c->w10 = 0;
    c->w14 = 0;
    c->w18 = 0;
    c->b334 = 0;
    c->wC = 0;
    c->w330 = 0;
    o->hook->wDC = (int)func_1CB6F8;
    o->w64 |= 0x40000;
    func_023C98(o->rec74, 0xC, D_002088E4[0]->wF8, -1);
    func_07A3C8(c->x20, 0, 0x44, 0x45, D_00224288);
    func_128E80(&tmp, o, D_0021DAA0);
    func_06BAC0(D_002088E4[0], D_0023E3B0, D_0021DAA0, 1, 0.6f, 0.4f, 10.0f);
    return 1;
}
