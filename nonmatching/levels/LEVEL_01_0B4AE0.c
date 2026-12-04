/* USA LEVEL_01.REL, 172-byte body. Pinned GNU EE links 120 bytes,
 * with the first differing word at +0x04.
 * Retail uses a countdown reread and separate indexed level accesses.
 * Retry when a single-record layout can reproduce those distinct live ranges.
 */

typedef struct {
    unsigned int countdown;
    int level;
    float amount;
} Slot;

extern Slot D_003284A0[2];

void func_0B4AE0(void)
{
    Slot *slot = D_003284A0;
    int index;

    for (index = 0; index < 2; ++index, ++slot) {
        if (slot->countdown != 0)
            --slot->countdown;
        if (slot->countdown != 0)
            slot->level = (int)((unsigned int)slot->level + 8U);
        else
            slot->level = (int)((unsigned int)slot->level - 8U);

        if (D_003284A0[index].level > 255)
            D_003284A0[index].level = 255;
        if (D_003284A0[index].level < 0)
            D_003284A0[index].level = 0;
    }
}
