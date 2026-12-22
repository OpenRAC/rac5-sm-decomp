/* RAC5 role
 * Symbol: InitTLBFunctions
 * Name: InitTLBFunctions
 * Kind: recovered
 * Subsystem: Kernel / Startup
 * Confidence: high
 * Behavior: Copies the kernel extension into kernel memory, flushes the caches
 *   and installs its system calls. The first three come from the table
 *   directly, the next five through a lookup, and call 3 also supplies the
 *   program argument block.
 * Evidence: The boot symbol table names this address and _InitSys calls it. The
 *   copy goes to 0x80075000. D_01F00340 pairs system call numbers with handler
 *   addresses.
 * Scope: SCUS_976.15, BOOT 0x01EDA438, one placement
 */

/* USA boot 0x01EDA438, 196 bytes. The table cursor starts in the loop
 * initializer together with the index.
 */
struct KernelTableEntry {
    int slot;
    void *handler_address;
};

extern const struct KernelTableEntry D_01F00340[];
extern const unsigned char D_01EFFFC0[];
extern void *_kExecArg;

extern void func_01EDA428(int slot, void *handler_address);
extern void func_01EDA3D0(void *destination, const void *source, unsigned int size);
extern void *func_01EDA418(int slot);
extern void FlushCache(int operation);

void InitTLBFunctions(void)
{
    const struct KernelTableEntry *table = D_01F00340;
    const struct KernelTableEntry *entry;
    unsigned int i;

    func_01EDA428(table[0].slot, table[0].handler_address);
    func_01EDA3D0((void *)0x80075000u, D_01EFFFC0, 0x330);
    FlushCache(0);
    FlushCache(2);
    func_01EDA428(table[1].slot, table[1].handler_address);
    func_01EDA428(table[2].slot, table[2].handler_address);
    for (i = 3, entry = table + 3; i < 8; ++i, ++entry) {
        void *handler_address = func_01EDA418(entry->slot);
        func_01EDA428(entry->slot, handler_address);
    }
    _kExecArg = func_01EDA418(3);
}
