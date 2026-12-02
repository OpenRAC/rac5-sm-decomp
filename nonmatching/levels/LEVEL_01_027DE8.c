/* USA LEVEL_01.REL:0x027DE8, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 188/208 bytes, 48 differing words, first difference +0x4.
 * Isolated links reproduced the complete body at 0/11 placements.
 * Reopen: Recover the per-iteration row pointer reload and the pointer load after the key store, then reconcile ignored-return callers and resolve the settings holder per module.
 * No matching credit.
 */
typedef struct {
    int key;
    unsigned char state;
    unsigned char pad05[3];
} Slot;

typedef struct {
    unsigned char pad000[0xcc0];
    Slot slots[100][4];
} LevelSettings;

extern LevelSettings *D_001F3FAC;

int func_027DE8(unsigned int row, int key, int state)
{
    int success = 0;
    if (row < 100) {
        int found = -1;
        int freeSlot = -1;
        unsigned int i = 0;
        while (D_001F3FAC->slots[row][i].key != key) {
            if (D_001F3FAC->slots[row][i].key == 0)
                freeSlot = i;
            ++i;
            if (i >= 4)
                break;
        }
        if (i < 4)
            found = i;

        if (found >= 0) {
            D_001F3FAC->slots[row][found].state = state;
            success = 1;
        } else if (freeSlot >= 0) {
            D_001F3FAC->slots[row][freeSlot].key = key;
            D_001F3FAC->slots[row][freeSlot].state = state;
            success = 1;
        }
    }
    return success;
}
