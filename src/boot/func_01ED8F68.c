/* RAC5 role
 * Symbol: func_01ED8F68
 * Name: CopyProgramArguments
 * Kind: descriptive
 * Subsystem: Kernel library / Program start
 * Confidence: high
 * Behavior: Copies a program name and at most 15 arguments into the argument
 *   area of the kernel and returns the address of the copied texts. The
 *   pointers come first and the texts follow at offset 0x40.
 * Evidence: LoadExecPS2 calls this body at 0x01ED9098. It installs the body
 *   at 0x01ED8F28 as system call 0x5A and writes to the area at _kExecArg,
 *   whose address InitTLBFunctions asks from the kernel.
 * Scope: SCUS_976.15, BOOT 0x01ED8F68, one placement
 */

/* USA boot 0x01ED8F68, 280 bytes. */
struct KernelTableEntry {
    int slot;
    void *handler;
};

typedef struct {
    char *pointer[16];
    char text[1];                   /* 0x40 */
} KernelArguments;

extern KernelArguments *_kExecArg;
extern struct KernelTableEntry D_01EFF7E0[1];
extern void func_01ED8F58(int slot, void *handler);
extern int func_01ED8F18(void *destination, const void *source, unsigned int size);
extern unsigned int strlen(const char *text);

char *func_01ED8F68(const char *program, int count, char **arguments)
{
    char **pointer = _kExecArg->pointer;
    char *position = _kExecArg->text;
    char *text = position;
    unsigned int size;
    int i;

    func_01ED8F58(D_01EFF7E0[0].slot, D_01EFF7E0[0].handler);
    if (count >= 16)
        count = 15;
    func_01ED8F18(pointer, &position, 4);
    pointer++;
    size = strlen(program) + 1;
    func_01ED8F18(position, program, size);
    position += size;
    for (i = 0; i < count; i++) {
        func_01ED8F18(pointer, &position, 4);
        pointer++;
        size = strlen(arguments[i]) + 1;
        func_01ED8F18(position, arguments[i], size);
        position += size;
    }
    return text;
}
