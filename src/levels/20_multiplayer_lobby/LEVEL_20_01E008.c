/* RAC5 role
 * Symbol: func_01E008
 * Name: FillEquipmentStateBits
 * Kind: inferred
 * Subsystem: Multiplayer / Equipment menu
 * Confidence: medium
 * Behavior: Writes up to six state bits for one equipment kind. Kind 2 and
 *   kind 5 use fixed slot queries. For every other kind the first two bits
 *   tell whether the level is above 1, taken from the argument or looked up
 *   when it is -1. The remaining four bits combine that answer with whether
 *   each of two modification slots is set, and are left alone when the slot is
 *   not available.
 * Evidence: func_01F8D0 returns an integer field of a record, func_01F568
 *   tests it against 1, func_01F2E0 finds the table index of a slot and
 *   func_01F360 tests a byte for that slot. That the records describe
 *   equipment comes from the shared slot matching source; the use of the bits
 *   is not shown here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x01E008; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x01E008 */
typedef struct {
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
    unsigned short b4 : 1;
    unsigned short b5 : 1;
} Flags;

extern int func_01F360(int owner, int slot, int column);
extern int func_01F8D0(unsigned int index, int column);
extern int func_01F568(int mode, int field);
extern unsigned int func_01F2E0(unsigned int owner, int slot);
extern int func_01F1D0(int first, int second, unsigned int index, int fourth);

/* Clears the bit when the state holds and sets it otherwise. */
#define SET_UNLESS(bit, state) \
    if (state)                 \
        bit = 0;               \
    else                       \
        bit = 1;

static __inline__ int IsUpgraded(int kind, int column, int level)
{
    if (level != -1) {
        return level > 1;
    }
    return func_01F568(kind, column);
}

static __inline__ int Either(int a, int b)
{
    return a || b;
}

void func_01E008(Flags *f, int kind, int column, int level)
{
    if (kind == 2) {
        int set = func_01F360(2, 1, column);
        unsigned char state = set ^ 1;

        SET_UNLESS(f->b1, state)
        SET_UNLESS(f->b2, set)
        f->b3 = 1;
    } else if (kind == 5) {
        int set = func_01F360(5, 0xB, -1);
        int value = level == -1 ? func_01F8D0(5, -1) : level;
        unsigned char state = Either(set, value);

        SET_UNLESS(f->b1, state)
    } else {
        int upgraded = IsUpgraded(kind, column, level);
        unsigned char state = upgraded ^ 1;
        int slot;

        SET_UNLESS(f->b0, state)
        SET_UNLESS(f->b1, upgraded)
        slot = func_01F2E0(kind, 0);
        if (func_01F1D0(kind, slot, 0, column)) {
            int set = func_01F360(kind, slot, column);
            int both = (upgraded ^ 1) & 1;

            if (!set) {
                both = 0;
            }
            SET_UNLESS(f->b2, both)
            both = set != 0;
            if (!upgraded) {
                both = 0;
            }
            SET_UNLESS(f->b3, both)
        }
        slot = func_01F2E0(kind, 1);
        if (func_01F1D0(kind, slot, 1, column)) {
            int set = func_01F360(kind, slot, column);
            int both = (upgraded ^ 1) & 1;

            if (!set) {
                both = 0;
            }
            SET_UNLESS(f->b4, both)
            both = set != 0;
            if (!upgraded) {
                both = 0;
            }
            SET_UNLESS(f->b5, both)
        }
    }
}
