/* USA boot 01ED6AB0.
 * Isolated sdk991111 -O2 -G0 SN link reproduces all 200 body bytes.
 * The directory descriptor follows the file-slot lock and allocation path.
 * Both descriptor paths release the slot semaphore. Failure clears the
 * reserved slot and success returns its table index.
 */
struct SifFileSlot {
    int fd;
    int flags;
    int reserved8;
    int reservedC;
};

extern struct SifFileSlot D_01FE6E40[];
extern int D_01EFEFDC;
extern int D_01EFEFE8;
extern int F_lock(int mode);
extern void F_unlock(void);
extern int sceFsInit(void);
extern struct SifFileSlot *H_slotalloc(void);
extern int func_1ED6478(const char *path, int mode);
extern int WaitSema(int sema);
extern int SignalSema(int sema);

int sceDopen(const char *path)
{
    struct SifFileSlot *slot;
    int fd;

    F_lock(9);
    if (D_01EFEFDC == 0)
        sceFsInit();
    F_unlock();

    slot = H_slotalloc();
    if (slot == 0)
        return -19;

    fd = func_1ED6478(path, 9);
    if (fd < 0) {
        WaitSema(D_01EFEFE8);
        slot->flags = 0;
        SignalSema(D_01EFEFE8);
        return fd;
    }

    WaitSema(D_01EFEFE8);
    slot->fd = fd;
    fd = slot - D_01FE6E40;
    SignalSema(D_01EFEFE8);
    return fd;
}
