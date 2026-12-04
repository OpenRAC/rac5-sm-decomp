/* USA SCUS_976.15, 0x01ED52F8, 84-byte body.
 * Lazily creates the file I/O lock. Only three fields of the local
 * semaphore record are assigned in the retail body.
 */
struct FileIoSemaphore {
    int count;
    int max_count;
    int initial_count;
    int wait_threads;
    int attributes;
    const char *name;
};

extern int D_01EFEFE4;
extern int CreateSema(struct FileIoSemaphore *);

void func_01ED52F8(void)
{
    struct FileIoSemaphore sema;

    if (D_01EFEFE4 == -1) {
        sema.initial_count = 1;
        sema.name = "SceStdioFioSema";
        sema.max_count = 1;
        D_01EFEFE4 = CreateSema(&sema);
    }
}
