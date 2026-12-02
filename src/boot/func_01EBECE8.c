struct MemoryCardHandle {
    unsigned char reserved_00[0x0C];
    unsigned short used;
    unsigned char reserved_0E[2];
};

extern struct MemoryCardHandle D_01FDAEB0[8];

int func_01EBECE8(unsigned int index)
{
    struct MemoryCardHandle *handle;

    if (index < 8) {
        handle = &D_01FDAEB0[index];
        if (handle->used != 0)
            goto release;
    }
    return -9;

release:
    handle->used = 0;
    return 0;
}
