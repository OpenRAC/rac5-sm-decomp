/*
 * USA boot [0x01EDA438, 0x01EDA4FC), followed by four alignment bytes.
 * sdk991111 -O2 -G0 with the pinned GNU assembler emits 196 bytes. The
 * isolated SN link differs in two words, first at +0x64. The differences
 * exchange the two argument loads around the third installer call.
 * Revisit the pre-reload scheduling of that call with InitExecPS2 as a
 * control for the same compiler and kernel argument roles.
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
    const struct KernelTableEntry *entry = table + 3;
    unsigned int i;

    func_01EDA428(table[0].slot, table[0].handler_address);
    func_01EDA3D0((void *)0x80075000u, D_01EFFFC0, 0x330);
    FlushCache(0);
    FlushCache(2);
    func_01EDA428(table[1].slot, table[1].handler_address);
    func_01EDA428(table[2].slot, table[2].handler_address);
    for (i = 3; i < 8; ++i, ++entry) {
        void *handler_address = func_01EDA418(entry->slot);
        func_01EDA428(entry->slot, handler_address);
    }
    _kExecArg = func_01EDA418(3);
}
