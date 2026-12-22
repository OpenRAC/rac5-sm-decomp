/* RAC5 role
 * Symbol: func_0BAD60
 * Name: RefreshRequirementColors
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: For each of the fourteen entries of the table D_00171518 it
 *   counts the bits set in the save bytes 0x77 to 0x7C of the block at +0x8C0
 *   and stores the count in D_0015333C. An entry whose requirement is met and
 *   whose save bit is set gets white, every other entry gets gray, and the
 *   color is written to both cells of its menu row.
 * Evidence: The caller builds the fourteen rows of the same menu D_00281BD8
 *   from the same table and count, then calls this function. func_024988 tests
 *   one bit of the save word at +0x1940 and func_0A7D48 stores the three
 *   colors of a cell. What the collected items are is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BAD60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BAD60 */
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

extern Slot D_00171518[];
extern Save *D_0015332C;
extern unsigned int D_0015333C;
extern int D_00281BD8[];

extern int func_024988(unsigned int bit);
extern int func_0A7D48(int *set, unsigned int index, int slot, int a, int b, int c, int unused);

static __inline__ unsigned int CountCollected(void)
{
    unsigned int count = 0;
    unsigned int i;
    unsigned char bit;

    for (i = 0x77; i < 0x7D; i++) {
        for (bit = 1; bit != 0; bit <<= 1) {
            if (D_0015332C->bits[i] & bit)
                count++;
        }
    }
    return count;
}

void func_0BAD60(void)
{
    unsigned int i;

    for (i = 0; i < 14; i++) {
        Slot *slot = &D_00171518[i];
        int *set = D_00281BD8;
        unsigned int count = CountCollected();
        unsigned int color;

        D_0015333C = count;
        if (count >= slot->required)
            color = func_024988(slot->bit) ? 0xFFFFFFFF : 0xFF808080;
        else
            color = 0xFF808080;
        func_0A7D48(set, i, 0, color, color, 0xFF808080, 0);
        func_0A7D48(set, i, 1, color, color, 0xFF808080, 0);
    }
}
