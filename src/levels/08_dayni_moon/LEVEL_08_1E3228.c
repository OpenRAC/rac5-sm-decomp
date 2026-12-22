/* RAC5 role
 * Symbol: func_1E3228
 * Name: ActivateLevel08SkillPoints
 * Kind: descriptive
 * Subsystem: Moby / SkillPoint_L08
 * Confidence: high
 * Behavior: Clears two status bytes, sets flag 0x20 and resets the shared
 *   state block. Relocates three offsets of the record and returns 0 when one
 *   is missing. Otherwise sets three state bytes to 0x40 or 1 from saved bits
 *   and returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of SkillPoint_L08.
 *   func_028EA0 clears the block at D_002801B0 and func_027AD8 tests bits 5, 6
 *   and 4 of index 0x7A. The accepted update function of the same block treats
 *   0x40 as finished. The third offset also needs a nonzero word at +0x40.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1E3228; one complete USA placement
 */

/* LEVEL_08.REL:0x1E3228 */
typedef struct {
    int w0;
    int w4;
    int w8;
} Rec;

typedef struct {
    char pad00[0x54];
    Rec *rec;
    char pad58[0x64 - 0x58];
    unsigned int flags;
    char pad68[0x76 - 0x68];
    unsigned char b76;
    unsigned char b77;
} Obj;

extern int D_0024FC54;
extern unsigned char D_002801B0[];
extern void func_028EA0(void);
extern unsigned int func_027AD8(int index, unsigned int bit);

static __inline__ int ResolveLink(int *slot)
{
    int target;

    if (*slot == 0)
        return 0;
    target = D_0024FC54 + *slot;
    if (*(int *)(target + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = target;
    return 1;
}

int func_1E3228(Obj *o)
{
    Rec *rec;
    int a;
    int b;
    int ok1;
    int ok2;
    int ok3;
    int r;
    int bad;

    o->b76 = 0;
    rec = o->rec;
    o->b77 = 0;
    o->flags = o->flags | 0x20;
    func_028EA0();
    a = rec->w0;
    if (a == 0) {
        ok1 = 0;
    } else {
        rec->w0 = D_0024FC54 + a;
        ok1 = 1;
    }
    bad = ok1 ^ 1;
    b = rec->w4;
    if (b == 0) {
        ok2 = 0;
    } else {
        rec->w4 = D_0024FC54 + b;
        ok2 = 1;
    }
    if (!ok2)
        bad = 1;
    ok3 = ResolveLink(&rec->w8);
    if (!ok3 || bad)
        return 0;
    {
        if (func_027AD8(0x7A, 5) != 0)
            D_002801B0[0xD] = 0x40;
        else
            D_002801B0[0xD] = 1;
        if (func_027AD8(0x7A, 6) != 0)
            D_002801B0[0xE] = 0x40;
        else
            D_002801B0[0xE] = 1;
        if (func_027AD8(0x7A, 4) != 0)
            D_002801B0[0xC] = 0x40;
        else
            D_002801B0[0xC] = 1;
    }
    return 1;
}
