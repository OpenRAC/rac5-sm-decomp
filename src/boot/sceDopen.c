/* RAC5 role
 * Symbol: sceDopen
 * Name: sceDopen
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Opens a directory through the file service of the I/O processor.
 *   Starts the service when needed, reserves a descriptor, sends the path and
 *   stores the descriptor of the service. Returns the index of the descriptor,
 *   -19 when none is free, or the error of the service, in which case the
 *   descriptor is free again.
 * Evidence: The boot symbol table names this address. func_01ED6478 sends
 *   the path with command 9 and H_slotalloc reserves an entry of D_01FE6E40.
 *   The semaphore D_01EFEFE8 protects that table.
 * Scope: SCUS_976.15, BOOT 0x01ED6AB0, one placement
 */

/* USA boot 0x01ED6AB0, 200 bytes. */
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
extern int func_01ED6478(const char *path, int command);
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

    fd = func_01ED6478(path, 9);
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
