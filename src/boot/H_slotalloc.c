/* Reserve a free file slot and release the table semaphore on either path. */
typedef struct {
    int handle;
    int flags;
    int reserved8;
    int reservedC;
} FileSlot;

extern FileSlot D_01FE6E40[32];
extern int D_01EFEFE8;
extern void fs_ensure_ready_01ED4CE0(void);
extern int WaitSema(int id);
extern int SignalSema(int id);

FileSlot *H_slotalloc(void) {
    FileSlot *slot;
    fs_ensure_ready_01ED4CE0();
    WaitSema(D_01EFEFE8);
    for (slot = D_01FE6E40; slot < D_01FE6E40 + 32; ++slot) {
        if (slot->flags == 0) {
            slot->flags = 0x10000000;
            SignalSema(D_01EFEFE8);
            return slot;
        }
    }
    SignalSema(D_01EFEFE8);
    return 0;
}
