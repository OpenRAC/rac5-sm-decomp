/* USA SCUS_976.15 boot: ps2fioOpenPartition, 0x01EBC618.
 * Observed body: 208 bytes, it fills its interval.
 * Measured 29 November 2026: all 208 body bytes are exact after independent
 * SN linking at the retail address under prodg2953 and prodg2953 as=ps2eeas (ProDG
 * 3.01 driver, -O2 -G0); pinned and gnu-ee-trial are 176/208.
 * The default tools are rebuilt, not hash-qualified. This is an unaccepted
 * witness: complete-program integration, boundaries, types and qualification
 * require separate review. No promotion or matching credit is claimed here.
 * Reconstructed from the retail boot. Looks up the device, fails with -0x13
 * if none and -0x30 if it has no open-partition entry point, allocates a
 * handle slot, stores the device in it, and calls the entry point with the
 * four arguments; on failure the slot is freed, otherwise the returned
 * descriptor is stored in the slot and the slot index is returned.
 * The shape is the same as ps2fioOpen with four forwarded arguments.
 * Route: measured with `prodg2953 -O2 -G0`, the selector of the accepted
 * ps2fio siblings; config/cflags.txt has no entry for this file yet.
 */
typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    unsigned int pad00[29];
    int (*openpart)(const char *, int, int, int);   /* +0x74 */
};

typedef struct {
    fio_dev_t *dev;
    short fd;
    short used;
} fio_handle_t;

extern fio_handle_t ps2fio_dev_table[16];
extern fio_dev_t *func_1EBB8C0(const char *);
extern int ps2fioAllocHandle(void);
extern void ps2fioFreeHandle(int);

int ps2fioOpenPartition(const char *a0, int a1, int a2, int a3)
{
    fio_dev_t *d = func_1EBB8C0(a0);
    fio_handle_t *h;
    int idx;
    int r;

    if (d == 0)
        return -0x13;
    if (d->openpart == 0)
        return -0x30;
    idx = ps2fioAllocHandle();
    h = &ps2fio_dev_table[idx];
    h->dev = d;
    r = d->openpart(a0, a1, a2, a3);
    if (r < 0) {
        ps2fioFreeHandle(idx);
        return r;
    }
    h->fd = r;
    return idx;
}
