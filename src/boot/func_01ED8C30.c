/* RAC5 role
 * Symbol: func_01ED8C30
 * Name: FindSystemCallTable
 * Kind: descriptive
 * Subsystem: Kernel library / Startup
 * Confidence: high
 * Behavior: Finds the address of the system call table of the kernel and
 *   stores it in D_01EFF000. Installs two system calls of its own, searches
 *   the kernel memory for both handler addresses and repeats the search until
 *   both positions give the same table start.
 * Evidence: _InitSys calls this body early. The two handlers are
 *   func_01ED8BD8 and func_01ED8BA0, and the offsets match the call numbers
 *   0x83 and 0x5A.
 * Scope: SCUS_976.15, BOOT 0x01ED8C30, one placement
 */

/* USA boot 0x01ED8C30, 252 bytes. */
struct KernelTableEntry {
    int slot;
    void *handler;
};

extern struct KernelTableEntry D_01EFF008[2];
extern unsigned int *D_01EFF000;            /* the system call table */
extern void func_01ED8D30(int slot, void *handler);
extern unsigned int *func_01ED8C18(void *start, void *end, void *value);
extern int func_01ED8BA0();
extern unsigned int *func_01ED8BD8();

void func_01ED8C30(void)
{
    unsigned int *find_slot;
    unsigned int *copy_slot;

    func_01ED8D30(D_01EFF008[0].slot, D_01EFF008[0].handler);
    func_01ED8D30(D_01EFF008[1].slot, D_01EFF008[1].handler);
    find_slot = func_01ED8C18((void *)0x80000000, (void *)0x80080000, func_01ED8BD8);
    copy_slot = func_01ED8C18((void *)0x80000000, (void *)0x80080000, func_01ED8BA0);
    while (find_slot - 0x83 != copy_slot - 0x5A) {
        if (find_slot - 0x83 < copy_slot - 0x5A)
            find_slot = func_01ED8C18(find_slot + 1, (void *)0x80080000, func_01ED8BD8);
        else
            copy_slot = func_01ED8C18(copy_slot + 1, (void *)0x80080000, func_01ED8BA0);
    }
    D_01EFF000 = find_slot - 0x83;
}
