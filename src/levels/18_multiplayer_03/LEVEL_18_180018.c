/* RAC5 role
 * Symbol: func_180018
 * Name: Wrench::activate
 * Kind: recovered
 * Subsystem: Weapons / Wrench
 * Confidence: high
 * Behavior: Activates the wrench. It clears its record and its three armor
 *   effect records, installs the per-frame callback, sends the view settings
 *   of the weapon to the player, sets the late update flag and prepares one
 *   particle block. Returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of Wrench. func_180D30 runs the armor effects and tests
 *   the swing for hits, func_10AD68 resets the effect records, func_05C418
 *   copies the view settings and func_087960 initializes a particle block for
 *   the group in D_001BF924.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x180018; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x180018 */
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

extern Block *D_001A3594[1];
extern Sample D_001D9680;
extern Sample D_001CE298;
extern int D_001BF924;
extern void *memset(void *, int, unsigned int);
extern void func_10AD68(void *p);
extern void func_180D30(void *object);
extern void func_05C418(Block *blk, Sample *first, Sample *second, int mode, float fx, float fy, float fz);
extern void func_087960(void *p, int a, int b);

int func_180018(Obj *o)
{
    Rec *r = o->rec;

    memset(r, 0, 0x100);
    r->w00 = 0;
    func_10AD68(r->pad04);
    o->owner->handler = func_180D30;
    o->b46 = 0;
    r->bF8 = 0;
    r->wF4 = 0;
    func_05C418(D_001A3594[0], &D_001D9680, &D_001CE298, 0, 1.2f, 0.3f, 10.0f);
    o->flags64 |= 0x40000;
    r->bFE = 0;
    r->bFF = 0;
    func_087960(r->subE0, D_001BF924, 1);
    return 1;
}
