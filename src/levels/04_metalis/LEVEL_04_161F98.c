/* RAC5 role
 * Symbol: func_161F98
 * Name: Bombglove::activate
 * Kind: recovered
 * Subsystem: Weapons / Bomb Glove
 * Confidence: high
 * Behavior: Activates the Bomb Glove. It clears the record, prepares the
 *   animation request, refreshes the availability flags of the item part,
 *   installs the handler that throws the bomb and sends the view settings of
 *   the weapon to the player. It then sets flag 0x40000 of the object and
 *   returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of Bombglove. func_162618 creates the shot at the muzzle
 *   and uses up one round, func_0234B8 rewrites the flag bits of an item
 *   record for a gadget, here number 4, and func_06C820 copies the settings.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x161F98; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x161F98 */
typedef struct Sample {
    float f[2];
    int n;
} Sample;

typedef struct Block {
    char pad0[0xF8];
    int wF8;
} Block;

typedef struct Owner {
    char pad0[0xDC];
    void (*handler)(void *object);
} Owner;

typedef struct Obj {
    char pad0[0x48];
    Owner *owner;
    char pad4C[0xC];
    char *rec;
    char pad5C[8];
    unsigned int flags64;
    char pad68[0xC];
    int w74;
} Obj;

extern Block *D_0020DAA4;
extern Sample D_00237290;
extern Sample D_002372A0;
extern char D_00228F08[];
extern void *memset(void *, int, unsigned int);
extern int func_07AEE0(char *dst, int a, int b, int c, char *src);
extern void func_0234B8(int *dst, int a, int b, int c);
extern void func_162618(void *object);
extern void func_06C820(Block *blk, Sample *first, Sample *second, int mode, float fx, float fy, float fz);

int func_161F98(Obj *o)
{
    char *r = o->rec;
    Block *g;

    memset(r, 0, 0x44);
    func_07AEE0(r + 0x1C, 1, 0x44, 0x45, D_00228F08);
    g = D_0020DAA4;
    func_0234B8(&o->w74, 4, g->wF8, -1);
    o->owner->handler = func_162618;
    func_06C820(g, &D_00237290, &D_002372A0, 0, 1.2f, 0.3f, 10.0f);
    o->flags64 |= 0x40000;
    return 1;
}
