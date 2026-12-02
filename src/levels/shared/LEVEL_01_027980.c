/* USA LEVEL_01.REL:0x027980, 88 bytes.
 * Pinned GNU EE links this body exactly in LEVEL_01. The other level
 * placements need the corresponding local table pointer binding.
 * The first array and the adjacent auxiliary array are also used by
 * the slot registration routine at LEVEL_01:0x027898.
 */
typedef struct {
    unsigned char pad[0x864];
    unsigned int slots[8];
    unsigned int auxiliary[8];
} SlotTable;

extern struct {
    SlotTable *table;
} D_001F3FAC;

int func_027980(unsigned int key, int owner, int keep)
{
    unsigned int i;

    for (i = 0; i < 8; ++i) {
        SlotTable *table = D_001F3FAC.table;

        if (table->slots[i] == key) {
            if (keep)
                table->auxiliary[i] = key;
            else
                table->auxiliary[i] = 0;
            D_001F3FAC.table->slots[i] = 0;
            return 1;
        }
    }
    return 0;
}
