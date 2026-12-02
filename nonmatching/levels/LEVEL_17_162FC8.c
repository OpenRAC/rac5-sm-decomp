/* USA LEVEL_17.REL:0x162FC8, 148-byte target selection.
 * Adapted from the retained LEVEL_16:0x16BB98 form for this role.
 * Pinned GNU EE links 148 bytes, one different word at +0x28:
 * the initial failure branch enters after the retail padding word.
 * Reopen with original loop-entry alignment evidence and caller ABI review.
 */
extern unsigned char D_001D5390[];
extern int func_162F20(void *, void *);
extern void func_162AD0(void *, void *);
extern void *func_112478(unsigned int);

int func_162FC8(void *object)
{
    void *target = D_001D5390;
    unsigned int player;

    if (func_162F20(object, target)) {
        func_162AD0(object, target);
        return 1;
    }
    for (player = 1; player < 2; ++player) {
        target = func_112478(player);
        if (target && func_162F20(object, target)) {
            func_162AD0(object, target);
            return 1;
        }
    }
    return 0;
}
