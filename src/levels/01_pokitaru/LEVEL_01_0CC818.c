/* RAC5 role
 * Symbol: func_0CC818
 * Name: RefreshRequirementColors
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: For each of the fourteen entries of the table D_00214098 it
 *   counts the bits set in the save bytes 0x77 to 0x7C of the block at +0x8C0
 *   and stores the count in D_001F3FBC. An entry whose requirement is met and
 *   whose save bit is set gets white, every other entry gets gray, and the
 *   color is written to both cells of its menu row.
 * Evidence: The caller builds the fourteen rows of the same menu D_0032C018
 *   from the same table and count, then calls this function. func_02A3F0 tests
 *   one bit of the save word at +0x1940 and func_0B98A0 stores the three
 *   colors of a cell. What the collected items are is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0CC818; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0CC818 */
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

extern Slot D_00214098[];
extern Save *D_001F3FAC;
extern unsigned int D_001F3FBC;
extern int D_0032C018[];

extern int func_02A3F0(unsigned int bit);
extern int func_0B98A0(int *set, unsigned int index, int slot, int a, int b, int c, int unused);

static __inline__ unsigned int CountCollected(void)
{
    unsigned int count = 0;
    unsigned int i;
    unsigned char bit;

    for (i = 0x77; i < 0x7D; i++) {
        for (bit = 1; bit != 0; bit <<= 1) {
            if (D_001F3FAC->bits[i] & bit)
                count++;
        }
    }
    return count;
}

void func_0CC818(void)
{
    unsigned int i;

    for (i = 0; i < 14; i++) {
        Slot *slot = &D_00214098[i];
        int *set = D_0032C018;
        unsigned int count = CountCollected();
        unsigned int color;

        D_001F3FBC = count;
        if (count >= slot->required)
            color = func_02A3F0(slot->bit) ? 0xFFFFFFFF : 0xFF808080;
        else
            color = 0xFF808080;
        func_0B98A0(set, i, 0, color, color, 0xFF808080, 0);
        func_0B98A0(set, i, 1, color, color, 0xFF808080, 0);
    }
}
