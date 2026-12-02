struct FioHandle {
    void *device;
    short fd;
    short used;
};

extern struct FioHandle ps2fio_handles[16];

int func_01EBB960(int index)
{
    struct FioHandle *handle;

    if (index >= 0) {
        handle = &ps2fio_handles[index];
        if (handle->used == 1)
            goto release;
    }
    return -9;

release:
    handle->used = 0;
    return 0;
}
