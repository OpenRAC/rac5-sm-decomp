/* USA FRONTEND:0x0160D8. Copies valid memory-card slot IDs after applying compatibility remaps.
   Pinned build: 188/204 code bytes, 37 different words from +0x14, and all 10 table words differ.
   Recover the separate input and output lifetimes across the switch's default case. */
typedef struct {
    unsigned char unknown_00[0x0c];
    unsigned int id;
    unsigned char unknown_10[4];
} SaveSlotHeader;

extern int func_0207D0(int mode);
extern unsigned char func_0212B0(unsigned int slot);
extern SaveSlotHeader *func_0212D0(unsigned int slot);
extern int func_021948(unsigned int slot, unsigned int id);

void func_0160D8(void)
{
    unsigned int slot;
    SaveSlotHeader *header;
    unsigned int id;
    unsigned int mapped;

    if (!func_0207D0(0))
        return;

    for (slot = 0; slot < 4; ++slot) {
        if (func_0212B0(slot) != 1)
            continue;
        header = func_0212D0(slot);
        if (header == 0)
            continue;
        id = header->id;
        switch (id) {
        case 15:
            mapped = 11;
            break;
        case 21:
            mapped = 12;
            break;
        case 22:
            mapped = 3;
            break;
        case 23:
            mapped = 13;
            break;
        case 24:
            mapped = 14;
            break;
        default:
            mapped = id;
            break;
        }
        func_021948(slot, mapped);
    }
}
