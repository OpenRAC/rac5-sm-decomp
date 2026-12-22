/* RAC5 role
 * Symbol: func_024100
 * Name: AddGadgetPoints
 * Kind: descriptive
 * Subsystem: Gadgets / Upgrades
 * Confidence: medium
 * Behavior: Returns 0 when the gadget record cannot advance. Otherwise adds
 *   the given amount to the points field of the record; when the record is not
 *   a weapon at upgrade level 4 or more, the amount is first multiplied by a
 *   scale of at least 1 and capped at a third of the limit of the current
 *   level. When the total passes the limit, subtracts it, runs the upgrade
 *   call and returns 1.
 * Evidence: func_023F90 returns the 0x58-byte gadget record, func_024038 its
 *   stat block, func_024090 checks that the next level exists and func_023E28
 *   raises the level. The meaning of the record field at 0x48 and of
 *   D_00223780 is not settled.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x024100; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x024100 */
typedef struct Rec {
    char pad_00[0x3C];
    int level;
    char pad_40[4];
    unsigned int points;
    int bonus;
} Rec;

typedef struct Stats {
    char pad_00[0x20];
    unsigned int limit;
} Stats;

extern int D_00223780;

extern long long func_024090(int mode, int field);
extern int func_023F90(int slot, int bank);
extern int func_024C40(int slot, int bank);
extern void *func_024038(int slot, int entry, int table);
extern int func_023EC8(int slot, int step);
extern int func_027B98(void);
extern int func_1F42D0(float value);
extern void func_023E28(int slot, int bank);

static __inline__ int *MaxRef(int *a, int *b)
{
    return *a > *b ? a : b;
}

static __inline__ int BaseLevel(void)
{
    if (func_027B98() != 0)
        return D_00223780 + 10;
    return D_00223780;
}

static __inline__ int PointScale(Rec *rec)
{
    int base;
    int diff;
    int one;

    base = BaseLevel();
    if (rec->bonus != 0) {
        diff = base - rec->bonus - rec->level;
        one = 1;
        return *MaxRef(&diff, &one);
    }
    return 1;
}

int func_024100(int slot, unsigned int amount, int bank)
{
    Rec *rec;
    unsigned int limit;
    unsigned int scaled;
    unsigned int cap;

    if (func_024090(slot, bank) == 0)
        return 0;
    rec = (Rec *)func_023F90(slot, bank);
    limit = ((Stats *)func_024038(slot, func_024C40(slot, bank), -1))->limit;
    if (func_023EC8(slot, -1) == 0) {
        scaled = amount * PointScale(rec);
        amount = scaled;
        cap = func_1F42D0((float)limit * 0.33333298563957214f);
        if (cap < scaled)
            amount = cap;
    }
    rec->points += amount;
    if (limit < rec->points) {
        rec->points -= limit;
        func_023E28(slot, bank);
        return 1;
    }
    return 0;
}
