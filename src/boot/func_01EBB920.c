/*
 * USA boot SCUS_976.15 func_01EBB920 at 0x01EBB920.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link
 * reproduces all 60 body bytes.
 * Reserve the first free element of the 16-slot ps2fio handle table. The
 * signed 16-bit occupancy flag is at offset 6. Exhaustion returns -24.
 */

typedef struct fio_dev_s fio_dev_t;

typedef struct {
    fio_dev_t *dev;
    short fd;
    short used;
} fio_handle_t;

extern fio_handle_t ps2fio_handles[16];

int func_01EBB920(void)
{
    int index;
    fio_handle_t *handle = ps2fio_handles;

    for (index = 0; index < 16; ++index, ++handle) {
        if (handle->used == 0) {
            handle->used = 1;
            return index;
        }
    }
    return -24;
}
