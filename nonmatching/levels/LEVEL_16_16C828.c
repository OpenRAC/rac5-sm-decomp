/* USA LEVEL_16.REL:0x16C828.
 * pinned/gnu-ee-trial, 148/148 linked bytes, 1 differing words, first at +0x28.
 * Only the loop-entry branch differs. Reopen with evidence for the
 * internal join and the accepted one-argument caller contract.
 */
extern unsigned char D_001E4090[];
extern void *func_112CE8(unsigned int index);
extern int func_16C780(void *, void *);
extern void func_16C330(void *, void *);

int func_16C828(void *actor)
{
    void *target = D_001E4090;
    unsigned int i;

    if (func_16C780(actor, target)) {
found:
        func_16C330(actor, target);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        target = func_112CE8(i);
        if (target != 0 && func_16C780(actor, target))
            goto found;
    }
    return 0;
}
