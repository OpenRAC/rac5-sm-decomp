/*
 * USA boot [0x01EBDB10, 0x01EBDBB0). The pinned prodg2953 route reproduces
 * all 160 body bytes in an isolated SN link. Complete boot verification pending.
 */

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attributes;
    const char *name;
};

struct HddPowerOffThreadParameters {
    unsigned int reserved_00;
    void (*entry)(void *);
    unsigned char *stack;
    unsigned int stack_size;
    unsigned char *global_pointer;
    int initial_priority;
    unsigned int reserved_18[2];
    const char *option;
};

typedef void (*PowerOffCallback)(void *);

extern int CreateSema(struct SemaParam *parameters);
extern int CreateThread(struct HddPowerOffThreadParameters *parameters);
extern int StartThread(int thread, void *argument);
extern PowerOffCallback scePowerOffHandler(PowerOffCallback handler, void *argument);
extern void _hdddrvPowerOffThread(void *);
extern void func_01EBDAE8(void *);
extern unsigned char D_01FD8D60[];
extern unsigned char _gp[];
extern int D_01FD8D50;
extern int D_01FD8D54;

void func_01EBDB10(void)
{
    struct SemaParam semaphore;
    struct HddPowerOffThreadParameters thread;

    semaphore.max_count = 1;
    semaphore.init_count = 0;
    semaphore.name = 0;
    D_01FD8D54 = CreateSema(&semaphore);

    thread.stack_size = 8192;
    thread.entry = _hdddrvPowerOffThread;
    thread.initial_priority = 1;
    thread.global_pointer = _gp;
    thread.stack = D_01FD8D60;
    D_01FD8D50 = CreateThread(&thread);

    /* Both entries receive the semaphore ID in the argument word. */
    StartThread(D_01FD8D50, (void *)D_01FD8D54);
    scePowerOffHandler(func_01EBDAE8, (void *)D_01FD8D54);
}
