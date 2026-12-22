/* RAC5 role
 * Symbol: func_0A6448
 * Name: RefreshRequirementColors
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: For each of the fourteen entries of the table D_00129FD8 it
 *   counts the bits set in the save bytes 0x77 to 0x7C of the block at +0x8C0
 *   and stores the count in D_001041C8. An entry whose requirement is met and
 *   whose save bit is set gets white, every other entry gets gray, and the
 *   color is written to both cells of its menu row.
 * Evidence: The caller builds the fourteen rows of the same menu D_0019D8A8
 *   from the same table and count, then calls this function. func_024940 tests
 *   one bit of the save word at +0x1940 and func_092E20 stores the three
 *   colors of a cell. What the collected items are is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A6448; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A6448 */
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

extern Slot D_00129FD8[];
extern Save *D_00104194;
extern unsigned int D_001041C8;
extern int D_0019D8A8[];

extern int func_024940(unsigned int bit);
extern int func_092E20(int *set, unsigned int index, int slot, int a, int b, int c, int unused);

static __inline__ unsigned int CountCollected(void)
{
    unsigned int count = 0;
    unsigned int i;
    unsigned char bit;

    for (i = 0x77; i < 0x7D; i++) {
        for (bit = 1; bit != 0; bit <<= 1) {
            if (D_00104194->bits[i] & bit)
                count++;
        }
    }
    return count;
}

void func_0A6448(void)
{
    unsigned int i;

    for (i = 0; i < 14; i++) {
        Slot *slot = &D_00129FD8[i];
        int *set = D_0019D8A8;
        unsigned int count = CountCollected();
        unsigned int color;

        D_001041C8 = count;
        if (count >= slot->required)
            color = func_024940(slot->bit) ? 0xFFFFFFFF : 0xFF808080;
        else
            color = 0xFF808080;
        func_092E20(set, i, 0, color, color, 0xFF808080, 0);
        func_092E20(set, i, 1, color, color, 0xFF808080, 0);
    }
}
