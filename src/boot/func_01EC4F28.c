/*
 * USA boot [0x01EC4F28, 0x01EC4FA8).
 * The isolated SN link reproduces all 128 bytes with sdk991111 -O2 -G0
 * and the pinned GNU assembler. Complete boot qualification is pending.
 * CreateThread receives the memory-card RPC entry, its stack and the ELF
 * global pointer. Retail discards the result of StartThread.
 */
struct MemoryCardThreadParameters {
    unsigned int reserved_00;
    void (*entry)(void *);
    unsigned char *stack;
    unsigned int stack_size;
    unsigned char *global_pointer;
    int initial_priority;
    unsigned int reserved_18[2];
    const char *option;
};

extern void func_01EC4EC0(void *);
extern unsigned char D_01FE1610[];
extern unsigned char _gp[];
extern const char D_01F26670[];
extern int CreateThread(struct MemoryCardThreadParameters *parameters);
extern int StartThread(int thread, void *argument);

int func_01EC4F28(void)
{
    struct MemoryCardThreadParameters parameters;
    int thread;

    parameters.entry = func_01EC4EC0;
    parameters.stack = D_01FE1610;
    parameters.stack_size = 0x800;
    parameters.global_pointer = _gp;
    parameters.option = D_01F26670;
    parameters.initial_priority = 0;
    thread = CreateThread(&parameters);
    if (thread < 0)
        return -1;

    StartThread(thread, 0);
    return thread;
}
