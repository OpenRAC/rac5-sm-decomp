/* USA LEVEL_16.REL:0x16E0D8.
 * pinned/gnu-ee-trial, 148/148 linked bytes, 1 differing words, first at +0x28.
 * Only the loop-entry branch differs. Reopen with evidence for the
 * internal join and the accepted ignored-return caller contract.
 */
extern unsigned char D_001E4090[];
extern void *func_112CE8(unsigned int index);
extern int func_16DFE0(void *, void *);
extern void func_16DC38(void *, void *);

int func_16E0D8(void *actor)
{
    void *target = D_001E4090;
    unsigned int i;

    if (func_16DFE0(actor, target)) {
found:
        func_16DC38(actor, target);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        target = func_112CE8(i);
        if (target != 0 && func_16DFE0(actor, target))
            goto found;
    }
    return 0;
}
