/* RAC5 role
 * Symbol: func_1CE3C0
 * Name: ActivateLevelSkillPoints
 * Kind: descriptive
 * Subsystem: HUD / Skill points
 * Confidence: medium
 * Behavior: Sets flag 0x20 of the skill point object, clears two of its
 *   bytes and clears the shared status block. Then it writes one code byte for
 *   each of the bits 4, 5 and 6 of record 0x77: 0x40 when the bit is set and 1
 *   when it is not. For bit 6 the code is 1 only when a scan also finds an
 *   active entry of one of five classes, and 0x40 otherwise. Returns 1.
 * Evidence: The body is SkillPoint_L02::activate in the class table.
 *   func_027C98 reads one bit of the saved progress data, func_029110 clears
 *   the 16 bytes at D_00248430, and func_0891A0 scans the object entries for
 *   the five keys at D_0023F880 and leaves entry and index in the record at
 *   0x54. That a set bit means an already earned skill point follows from the
 *   class name; the drawing side is not checked here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1CE3C0; one complete USA placement
 */

/* LEVEL_02.REL:0x1CE3C0 */
typedef struct {
    int w0;
    int w4;
} Rec;

typedef struct {
    char pad0[0x54];
    Rec *rec;
    char pad58[0x64 - 0x58];
    unsigned int flags;
    char pad68[0x76 - 0x68];
    unsigned char b76;
    unsigned char b77;
} Obj;

typedef struct {
    char pad0[0xC];
    unsigned char b0C;
    unsigned char b0D;
    unsigned char b0E;
} Shared;

extern int D_0023F880[];
extern Shared D_00248430;
extern void func_029110(void);
extern unsigned int func_027C98(int index, unsigned int bit);
extern int func_0891A0(int *keys, int nkeys, char **out, unsigned int *idx);

int func_1CE3C0(Obj *o)
{
    Rec *r = o->rec;

    o->b77 = 0;
    o->flags |= 0x20;
    o->b76 = 0;
    func_029110();
    if (func_027C98(0x77, 4) != 0) {
        D_00248430.b0C = 0x40;
    } else {
        D_00248430.b0C = 1;
    }
    if (func_027C98(0x77, 5) != 0) {
        D_00248430.b0D = 0x40;
    } else {
        D_00248430.b0D = 1;
    }
    if (func_027C98(0x77, 6) != 0) {
        D_00248430.b0E = 0x40;
    } else {
        r->w4 = 0;
        r->w0 = 0;
        if (func_0891A0(D_0023F880, 5, (char **)r, (unsigned int *)&r->w4) != 0) {
            D_00248430.b0E = 1;
        } else {
            D_00248430.b0E = 0x40;
        }
    }
    return 1;
}
