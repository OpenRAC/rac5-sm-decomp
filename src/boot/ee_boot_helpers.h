/* Reviewed EE helpers that only boot functions call, beside ee_helpers.h in src/levels/shared. No
 * other header of the repository may hold inline assembly, and a source only at a marked site. The
 * rules are in working rule 6 of AGENTS.md: a function calls a helper where retail has the operation
 * and no C form gives it, and never writes that operation out. tools/c_source_policy.py pins this
 * text and refuses copies of it. A helper is not a match: the bytes of each function that calls it
 * are compared with retail.
 *
 * Every helper here comes from another decompilation of the series, under its name there:
 * - OpenRAC/rac1-decomp at b6d2aad4a344, include/common.h (GPL-3.0),
 * - OpenRAC/rac3-decomp at 081408d818d2, include/cpu.h and include/vu0.h (GPL-3.0).
 *
 * Include it with its pin, like ee_helpers.h, which holds CpuSync().
 */
#ifndef EE_BOOT_HELPERS_H
#define EE_BOOT_HELPERS_H

/* CpuSyncP: waits until the earlier instructions of the pipeline have completed.
 * Origin: CpuSyncP() of rac1-decomp and rac3-decomp.
 * Evidence: the vertical blank handler VsyncIntHand__Fi starts with sync and sync.p and is compiled
 * code besides. No compiler of the project gives sync.p from C. */
static __inline__ void CpuSyncP(void)
{
    __asm__ __volatile__("sync.p");
}

/* CpuEnableInt: enables interrupts again.
 * Origin: CpuEnableInt() of rac1-decomp, rac2-decomp and rac3-decomp.
 * Evidence: the interrupt handlers of the boot end with sync and ei before their compiled return:
 * VsyncIntHand__Fi, func_01EA3860, func_01EBDAE8, func_01ED1CB0 and func_01ED5430. */
static __inline__ void CpuEnableInt(void)
{
    __asm__ __volatile__("ei");
}

/* $gp, as the library code of the boot reads and switches it for the functions that a program
 * registers. The register is fixed for the compiler, so C has no form for it. Six forms, as retail
 * has them; all are helpers of rac3-decomp.
 *
 * CpuGetGp: a copy of $gp in another register, `daddu rd, $gp, $0`.
 * Evidence: sceSdRemote, sceSifAddCmdHandler, sceSifCallRpc, sceSifExecNotifyHandler. */
static __inline__ void *CpuGetGp(void)
{
    void *gp;

    __asm__ __volatile__("move %0, $28" : "=r"(gp));
    return gp;
}

/* CpuGp: $gp itself, for a plain store of the register, `sw $gp, ...`. A register variable, which
 * takes nothing from the compiler here: an assembly move would add the copy that retail does not have.
 * Evidence: scePadSetDmaCallback and scePowerOffHandler, where the store fills a delay slot, which
 * the compiler never does with a statement of assembly. */
static __inline__ void *CpuGp(void)
{
    register void *gp __asm__("$28");

    return gp;
}

/* CpuSwapGp: sets $gp and returns the value before, two moves next to each other.
 * Evidence: sceSdRemote, sceSifExecNotifyHandler and func_01ED4088 (H_request_end), also where
 * nobody uses the returned value: the first move stands there too. */
static __inline__ void *CpuSwapGp(void *gp)
{
    void *old;

    __asm__ __volatile__("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

/* CpuStoreGp: a store of $gp that may write any memory.
 * Evidence: iSetTimerHandler loads the flags of the timer again right behind this store, although
 * it has just written them from a register; the plain store of CpuGp() would not cause that. */
static __inline__ void CpuStoreGp(void **target)
{
    __asm__ __volatile__("sw $28, %0" : "=m"(*target) : : "memory");
}

/* CpuLoadGp: sets $gp from memory, `daddu rd, $gp, $0; lw $gp, ...`, and returns the value before.
 * Evidence: func_01EA3860, func_01EC27A8 and func_01ED5430, which call a registered function with
 * the $gp that was stored at its registration. */
static __inline__ void *CpuLoadGp(void **source)
{
    void *old;

    __asm__ __volatile__("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(*source) : "memory");
    return old;
}

/* CpuSetGp: sets $gp, `daddu $gp, rs, $0`, the end of the same three functions. */
static __inline__ void CpuSetGp(void *gp)
{
    __asm__ __volatile__("move $28, %0" : : "r"(gp) : "memory");
}

/* plzcw_asm: counts the bits of a word below the sign bit that are equal to it.
 * Origin: plzcw_asm() in include/vu0.h of rac3-decomp.
 * Evidence: mult64anddiv counts directly in a 32-bit register, `plzcw rd, rs`. The builtin of the
 * compiler takes and returns a quadword and costs four more instructions at each count. */
static __inline__ int plzcw_asm(int value)
{
    int bits;

    __asm__("plzcw %0, %1" : "=r"(bits) : "r"(value));
    return bits;
}

/* CpuGetCount: reads the cycle counter of the processor, coprocessor 0 register 9.
 * Origin: CpuGetCount() in include/cpu.h of rac3-decomp.
 * Evidence: RADTimerRead reads it once between two compiled statements, `mfc0 rd, Count`. The
 * compiler has no form for a register of coprocessor 0. */
static __inline__ unsigned int CpuGetCount(void)
{
    unsigned int count;

    __asm__ __volatile__("mfc0 %0, $9" : "=r"(count));
    return count;
}

#endif /* EE_BOOT_HELPERS_H */
