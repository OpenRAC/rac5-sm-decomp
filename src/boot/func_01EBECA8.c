struct MemoryCardHandle {
    unsigned char reserved_00[0x0C];
    unsigned short used;
    unsigned char reserved_0E[2];
};

extern struct MemoryCardHandle D_01FDAEB0[8];

int func_01EBECA8(void)
{
    int index;
    struct MemoryCardHandle *slot = D_01FDAEB0;

    for (index = 0; index < 8; ++index, ++slot) {
        if (slot->used == 0) {
            slot->used = 1;
            return index;
        }
    }
    return -24;
}
