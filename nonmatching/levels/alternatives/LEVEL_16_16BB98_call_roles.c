/* USA LEVEL_16.REL:0x16BB98.
 * pinned/gnu-ee-trial, 148/148 linked bytes, 1 differing words, first at +0x28.
 * Only the loop-entry branch differs. Reopen with evidence for the
 * internal join at the preceding no-op and reconcile existing caller
 * prototypes.
 */
extern unsigned char D_001E4090[];
extern void *func_112CE8(unsigned int index);
extern int func_16AE80(void *, void *);
extern void func_16B4A8(void *, void *);

int func_16BB98(void *actor)
{
    void *target = D_001E4090;
    unsigned int i;

    if (func_16AE80(actor, target)) {
found:
        func_16B4A8(actor, target);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        target = func_112CE8(i);
        if (target != 0 && func_16AE80(actor, target))
            goto found;
    }
    return 0;
}
