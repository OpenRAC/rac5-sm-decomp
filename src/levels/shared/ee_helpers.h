/* Reviewed EE helpers for all sources; src/boot/ee_boot_helpers.h holds more for the boot alone.
 *
 * The rule comes from OpenRAC/rac1-decomp and OpenRAC/rac2-decomp, whose include/common.h holds such
 * helpers: a function calls a shared helper where retail has the operation and no C form gives it,
 * and never writes that operation out. tools/c_source_policy.py pins this text and refuses copies of
 * it; other inline assembly needs a FAKEMATCH mark at its site (working rule 6 of AGENTS.md). A
 * helper is not a match: the bytes of each function that calls it are compared with retail.
 *
 * Include it with its pin, like the other shared headers of the level and boot sources.
 */
#ifndef EE_HELPERS_H
#define EE_HELPERS_H

typedef unsigned int u128 __attribute__((mode(TI)));

/* CpuSync: waits until all earlier loads and stores have completed.
 * Origin: CpuSync() in include/common.h of OpenRAC/rac1-decomp at 054c0f43780f (GPL-3.0); rac2-decomp
 * has it under the same name.
 * Evidence: SYSTEM_EndFrame__FbUi and its copies in FRONTEND and the levels run one sync between the
 * last write to the display list and the call that flushes the data cache. The SN compiler, which
 * gives every other word of these functions, has no form for the instruction. */
static __inline__ void CpuSync(void)
{
    __asm__ __volatile__("sync");
}

/* qpack: packs words into one quadword register, for a DMA tag.
 * Origin: written for this project. RAC1 and RAC2 have no such helper; it is an addition of the same
 * kind as their quadword helpers.
 * Evidence: the boot and the modules hold these six instructions next to each other in 253 places,
 * with 19 different choices of registers, so the compiler chooses them here too. No C or C++ form
 * gives them (blocker 16 in docs/contributing/matching-blockers.md).
 * Effect: less than the four parameters suggest, as in retail. The shifts work on the low doubleword
 * only: w0 and w1 become bits 0 to 63, w3 and w2 are shifted out, and bits 64 to 127 keep what the
 * register held before. The result is therefore an input too, and nothing sets it. Retail shows
 * that: the register is never the register of a word, and where calls come before the tag it is a
 * saved register, which only a value that exists from the start of the function needs. */
static __inline__ u128 qpack(unsigned int w3, unsigned int w2, unsigned int w1, unsigned int w0)
{
    u128 quad;

    __asm__ __volatile__(
        "dsll32 %0,%1,0\n\t"
        "or %0,%2,%0\n\t"
        "dsll32 %0,%0,0\n\t"
        "or %0,%3,%0\n\t"
        "dsll32 %0,%0,0\n\t"
        "or %0,%4,%0"
        : "+r"(quad)
        : "r"(w3), "r"(w2), "r"(w1), "r"(w0));
    return quad;
}

#endif /* EE_HELPERS_H */
