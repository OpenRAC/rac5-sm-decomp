/* RAC5 role
 * Symbol: func_17F9E0
 * Name: Wrench::activate
 * Kind: recovered
 * Subsystem: Weapons / Wrench
 * Confidence: high
 * Behavior: Activates the wrench. It clears its record and its three armor
 *   effect records, installs the per-frame callback, sends the view settings
 *   of the weapon to the player, sets the late update flag and prepares one
 *   particle block. Returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of Wrench. func_1806F8 runs the armor effects and tests
 *   the swing for hits, func_10C0B8 resets the effect records, func_05D910
 *   copies the view settings and func_088018 initializes a particle block for
 *   the group in D_001BE3FC.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17F9E0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x17F9E0 */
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

typedef struct Rec {
    int w00;
    char pad04[0xDC];
    char subE0[0x14];
    int wF4;
    unsigned char bF8;
    char padF9[5];
    unsigned char bFE;
    unsigned char bFF;
} Rec;

typedef struct Obj {
    char pad0[0x46];
    unsigned char b46;
    char pad47[1];
    Owner *owner;
    char pad4C[0xC];
    Rec *rec;
    char pad5C[8];
    unsigned int flags64;
} Obj;

extern Block *D_001A2114[1];
extern Sample D_001D93B0;
extern Sample D_001CCD18;
extern int D_001BE3FC;
extern void *memset(void *, int, unsigned int);
extern void func_10C0B8(void *p);
extern void func_1806F8(void *object);
extern void func_05D910(Block *blk, Sample *first, Sample *second, int mode, float fx, float fy, float fz);
extern void func_088018(void *p, int a, int b);

int func_17F9E0(Obj *o)
{
    Rec *r = o->rec;

    memset(r, 0, 0x100);
    r->w00 = 0;
    func_10C0B8(r->pad04);
    o->owner->handler = func_1806F8;
    o->b46 = 0;
    r->bF8 = 0;
    r->wF4 = 0;
    func_05D910(D_001A2114[0], &D_001D93B0, &D_001CCD18, 0, 1.2f, 0.3f, 10.0f);
    o->flags64 |= 0x40000;
    r->bFE = 0;
    r->bFF = 0;
    func_088018(r->subE0, D_001BE3FC, 1);
    return 1;
}
