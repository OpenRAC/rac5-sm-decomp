/* RAC5 role
 * Symbol: func_0ACE60
 * Name: RefreshRequirementColors
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: For each of the fourteen entries of the table D_00168818 it
 *   counts the bits set in the save bytes 0x77 to 0x7C of the block at +0x8C0
 *   and stores the count in D_00148C3C. An entry whose requirement is met and
 *   whose save bit is set gets white, every other entry gets gray, and the
 *   color is written to both cells of its menu row.
 * Evidence: The caller builds the fourteen rows of the same menu D_00243858
 *   from the same table and count, then calls this function. func_023BC8 tests
 *   one bit of the save word at +0x1940 and func_099EE8 stores the three
 *   colors of a cell. What the collected items are is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0ACE60, LEVEL_21.REL + 0x0ACE60; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0ACE60 */
typedef struct Slot {
    int id;
    unsigned int required;
    int w_08;
    unsigned int bit;
} Slot;

typedef struct Save {
    char pad_000[0x8C0];
    unsigned char bits[0x80];
} Save;

extern Slot D_00168818[];
extern Save *D_00148C2C;
extern unsigned int D_00148C3C;
extern int D_00243858[];

extern int func_023BC8(unsigned int bit);
extern int func_099EE8(int *set, unsigned int index, int slot, int a, int b, int c, int unused);

static __inline__ unsigned int CountCollected(void)
{
    unsigned int count = 0;
    unsigned int i;
    unsigned char bit;

    for (i = 0x77; i < 0x7D; i++) {
        for (bit = 1; bit != 0; bit <<= 1) {
            if (D_00148C2C->bits[i] & bit)
                count++;
        }
    }
    return count;
}

void func_0ACE60(void)
{
    unsigned int i;

    for (i = 0; i < 14; i++) {
        Slot *slot = &D_00168818[i];
        int *set = D_00243858;
        unsigned int count = CountCollected();
        unsigned int color;

        D_00148C3C = count;
        if (count >= slot->required)
            color = func_023BC8(slot->bit) ? 0xFFFFFFFF : 0xFF808080;
        else
            color = 0xFF808080;
        func_099EE8(set, i, 0, color, color, 0xFF808080, 0);
        func_099EE8(set, i, 1, color, color, 0xFF808080, 0);
    }
}
