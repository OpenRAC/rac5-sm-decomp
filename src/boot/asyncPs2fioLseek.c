/* USA boot asyncPs2fioLseek, 0x01EBD9F0..0x01EBDA60 (112 bytes).
 * The offset is signed and full-width through the queue and dispatcher.
 * The disc driver checks signed offsets before updating its file position.
 * The result here is the immediate enqueue status. The worker publishes
 * the seek result separately.
 */

struct ps2fio_ctx {
    unsigned char pad000[0xA00];
    int request;            /* +0xA00 */
    int whence;             /* +0xA04 */
    unsigned char padA08[8];
    long offset64; /* +0xA10 */
};

extern struct ps2fio_ctx ps2fio_ctx;    /* 0x01FD4240 */
extern int ps2fio_sema;                 /* 0x01FD4C6C */
extern int ps2fioBglock(int);           /* 0x01EBD2C0 */
extern int SignalSema(int);

int asyncPs2fioLseek(int fd, long offset, int whence)
{
    if (ps2fioBglock(6) < 0)
        return -0x40E;

    ps2fio_ctx.request = fd;
    ps2fio_ctx.offset64 = offset;
    ps2fio_ctx.whence = whence;
    SignalSema(ps2fio_sema);
    return 0;
}
