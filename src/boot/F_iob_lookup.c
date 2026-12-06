/* Look up a descriptor in the file table while holding its semaphore. */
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

FileSlot *F_iob_lookup(unsigned int descriptor) {
    FileSlot *slot;
    fs_ensure_ready_01ED4CE0();
    WaitSema(D_01EFEFE8);
    if (descriptor >= 32) {
        SignalSema(D_01EFEFE8);
        return 0;
    }
    slot = &D_01FE6E40[descriptor];
    SignalSema(D_01EFEFE8);
    return slot;
}
