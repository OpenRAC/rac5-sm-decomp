/* RAC5 role
 * Symbol: StartThread
 * Name: StartThread
 * Kind: recovered
 * Subsystem: Kernel library / Threads
 * Confidence: high
 * Behavior: Starts a dormant thread with an argument. Before the system call
 *   it writes the start frame at the top of the stack of the thread: all
 *   registers 0 and the argument in the place of the first parameter. Returns
 *   -1 in an interrupt handler or when the thread is not dormant.
 * Evidence: The boot symbol table names this address. ReferThreadStatus
 *   gives the stack and the state, and _StartThread is the system call.
 * Scope: SCUS_976.15, BOOT 0x01ED1B38, one placement
 */

/* USA boot 0x01ED1B38, 376 bytes. */
struct ThreadParam {
    int status;
    void *entry;
    unsigned char *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int reserved[3];
};

extern int QueryIntrContext(void);
extern int DIntr(void);
extern int EIntr(void);
extern int ReferThreadStatus(int, struct ThreadParam *);
extern int _StartThread(int, void *);

int StartThread(int id, void *arg)
{
    struct ThreadParam info;
    unsigned char *frame;
    int result;

    if (QueryIntrContext())
        return -1;
    if (!DIntr())
        return -1;
    result = ReferThreadStatus(id, &info);
    if (result < 0) {
        EIntr();
        return result;
    }
    if (info.status != 0x10) {
        EIntr();
        return -1;
    }
    frame = info.stack + info.stackSize - 0x2A0;
    /* FAKEMATCH: assembly block that fills the start frame: 36 quadwords of zero, the argument in the place of $a0, and
     * the four words 0x1C0 to 0x1F0 extended to 64 bits. Retail does all of it in this order through $t0 without the
     * scheduling of the compiler. OpenRAC/rac3-decomp has the same block in func_0011FD40. */
    __asm__ __volatile__(
        "sq $0, 0x0(%0)\n"
        "sq $0, 0x10(%0)\n"
        "sq $0, 0x20(%0)\n"
        "sq $0, 0x30(%0)\n"
        "sq $0, 0x40(%0)\n"
        "sq $0, 0x50(%0)\n"
        "sq $0, 0x60(%0)\n"
        "sq $0, 0x70(%0)\n"
        "sq $0, 0x80(%0)\n"
        "sq $0, 0x90(%0)\n"
        "sq $0, 0xA0(%0)\n"
        "sq $0, 0xB0(%0)\n"
        "sq $0, 0xC0(%0)\n"
        "sq $0, 0xD0(%0)\n"
        "sq $0, 0xE0(%0)\n"
        "sq $0, 0xF0(%0)\n"
        "sq $0, 0x100(%0)\n"
        "sq $0, 0x110(%0)\n"
        "sq $0, 0x120(%0)\n"
        "sq $0, 0x130(%0)\n"
        "sq $0, 0x140(%0)\n"
        "sq $0, 0x150(%0)\n"
        "sq $0, 0x160(%0)\n"
        "sq $0, 0x170(%0)\n"
        "sq $0, 0x180(%0)\n"
        "sq $0, 0x190(%0)\n"
        "sq $0, 0x1A0(%0)\n"
        "sq $0, 0x1B0(%0)\n"
        "sq $0, 0x200(%0)\n"
        "sq $0, 0x210(%0)\n"
        "sq $0, 0x220(%0)\n"
        "sq $0, 0x230(%0)\n"
        "sq $0, 0x240(%0)\n"
        "sq $0, 0x250(%0)\n"
        "sq $0, 0x260(%0)\n"
        "sq $0, 0x270(%0)\n"
        "sll $8, %1, 0\n"
        "sd $8, 0x40(%0)\n"
        "lw $8, 0x1C0(%0)\n"
        "sd $8, 0x1C0(%0)\n"
        "sd $0, 0x1C8(%0)\n"
        "lw $8, 0x1D0(%0)\n"
        "sd $8, 0x1D0(%0)\n"
        "sd $0, 0x1D8(%0)\n"
        "lw $8, 0x1E0(%0)\n"
        "sd $8, 0x1E0(%0)\n"
        "sd $0, 0x1E8(%0)\n"
        "lw $8, 0x1F0(%0)\n"
        "sd $8, 0x1F0(%0)\n"
        "sd $0, 0x1F8(%0)\n"
        : : "r"(frame), "r"(arg) : "$8", "memory");
    EIntr();
    return _StartThread(id, arg);
}
