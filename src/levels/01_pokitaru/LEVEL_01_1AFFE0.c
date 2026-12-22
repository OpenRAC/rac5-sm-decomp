/* RAC5 role
 * Symbol: func_1AFFE0
 * Name: ActivateLevel01SkillPoints
 * Kind: descriptive
 * Subsystem: Moby / SkillPoint_L01
 * Confidence: high
 * Behavior: Clears two status bytes, sets flag 0x20 and resets a shared
 *   block. Relocates the six offsets of the object's record, sets one global
 *   byte and clears another. Returns 1 when all six offsets were present,
 *   otherwise 0.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of SkillPoint_L01. Every
 *   offset is processed even after one is missing. func_028928 clears the
 *   block that also holds D_00230F38. The meaning of the two global bytes is
 *   open.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1AFFE0; one complete USA placement
 */

/* LEVEL_01.REL:0x1AFFE0 */
typedef struct {
    int w[6];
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

extern int D_00206D94;
extern unsigned char D_002087A4;
extern unsigned char D_00230F38;
extern void func_028928(void);

static __inline__ int Rebase(int *p)
{
    int ok;

    if (*p == 0) {
        ok = 0;
    } else {
        *p = D_00206D94 + *p;
        ok = 1;
    }
    return ok;
}

int func_1AFFE0(Obj *o)
{
    Rec *r;
    int bad;

    o->b76 = 0;
    o->b77 = 0;
    o->flags |= 0x20;
    r = o->rec;
    func_028928();
    bad = Rebase(&r->w[0]) ^ 1;
    if (!Rebase(&r->w[1]))
        bad = 1;
    if (!Rebase(&r->w[2]))
        bad = 1;
    if (!Rebase(&r->w[3]))
        bad = 1;
    if (!Rebase(&r->w[4]))
        bad = 1;
    if (!Rebase(&r->w[5]))
        bad = 1;
    D_002087A4 = 1;
    D_00230F38 = 0;
    if (bad)
        return 0;
    return 1;
}
