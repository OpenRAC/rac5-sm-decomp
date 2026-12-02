/*
 * USA SCUS_976.15 boot sceChstat at 0x01ED6FF0.
 * 588-byte retail body, measured with sdk991111 -O2 -G0 and the pinned GNU
 * assembler.
 * Isolated SN link produced 576 bytes with 147 differing words, first at +0x0.
 * The four-byte-aligned 64-byte copy has the measured block move. Revisit the
 * lifetime of the request base across the cache call.
 */

typedef struct {
    int count;
    int max_count;
    int initial_count;
    int waiting;
    int attributes;
    const char *name;
} SemaParameters;

extern int CreateSema(SemaParameters *);
extern int WaitSema(int);
extern int SignalSema(int);
extern int DeleteSema(int);
extern int func_1ED5350(int operation);
extern int func_1ED5380(void);
extern int func_1ED4DE0(void *, int, int, void *, int, void *, int,
                         void (*)(void *), void *, int);
extern unsigned char D_01FE6580[];
extern unsigned char D_01FE7040[];
extern int D_01EFEFDC;

typedef struct {
    unsigned int words[16];
} FileStat;

typedef struct {
    int semaphore;
    int *result;
    int result_size;
    unsigned int mask;
    FileStat stat;
    unsigned char path[0x400];
} ChstatRequest;

extern ChstatRequest D_01FE5940;
extern const char D_01F279B0[];
extern int sceFsInit(void);
extern void sceSifWriteBackDCache(void *, int);

int sceChstat(const unsigned char *path, const FileStat *stat, unsigned int mask)
{
    SemaParameters semaphore;
    int result;
    ChstatRequest *request = &D_01FE5940;
    int i, id, reply;

    func_1ED5350(0xd);
    if (!D_01EFEFDC)
        sceFsInit();

    for (i = 0; i < 0x400; ++i) {
        if ((request->path[i] = path[i]) == 0)
            break;
    }
    if (i == 0x400) {
        request->path[0x3ff] = 0;
        i = 0x3ff;
    }

    request->stat = *stat;
    request->mask = mask;
    semaphore.max_count = 1;
    semaphore.name = D_01F279B0;
    semaphore.initial_count = 0;
    id = CreateSema(&semaphore);
    request->result = &result;
    request->result_size = 4;
    request->semaphore = id;
    sceSifWriteBackDCache(request, sizeof(*request));

    if (func_1ED4DE0(D_01FE7040, 0xd, 0, request, i + 0x51,
                     D_01FE6580, 4, 0, 0, 0) < 0) {
        DeleteSema(id);
        func_1ED5380();
        return -11;
    }
    reply = *(volatile int *)((unsigned int)D_01FE6580 | 0x20000000);
    func_1ED5380();
    if (!reply) {
        DeleteSema(id);
        return -11;
    }
    WaitSema(id);
    DeleteSema(id);
    return result;
}
