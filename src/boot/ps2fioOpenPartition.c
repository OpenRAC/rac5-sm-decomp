/* RAC5 role
 * Symbol: ps2fioOpenPartition
 * Name: ps2fioOpenPartition
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Opens a partition through the device that owns the path and returns
 *   a new handle for it. Returns -0x13 without a device, -0x30 when the device
 *   cannot open partitions, or the negative device error after freeing the
 *   handle.
 * Evidence: The boot symbol table names this address. func_1EBB8C0 finds the
 *   device and ps2fioAllocHandle supplies the handle. ps2fioOpen has the same
 *   shape with another device entry.
 * Scope: SCUS_976.15, BOOT 0x01EBC618, one placement
 */

/* USA boot 0x01EBC618, 208 bytes. The device entry stands at offset 0x74. */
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
extern int ps2fioFreeHandle(int);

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
