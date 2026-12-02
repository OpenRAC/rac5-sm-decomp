/* LEVEL_19.REL:0x16EF90, 148-byte body.
 * Tests the primary target and the optional secondary target before applying the first successful result.
 * pinned links 148 bytes with 1 differing words,
 * beginning at +0x28.
 * Explain the entry branch landing on the alignment word and reconcile the integer result with the accepted caller.
 */
extern int func_16EE98(char *, char *);
extern void func_16EAF0(char *, char *);
extern char *func_113490(unsigned int);
extern char D_001E4210[];

int func_16EF90(char *object)
{
    char *target = D_001E4210;
    unsigned int index;

    if (func_16EE98(object, target)) {
found:
        func_16EAF0(object, target);
        return 1;
    }

    for (index = 1; index < 2; index++) {
        target = func_113490(index);
        if (target != 0 && func_16EE98(object, target))
            goto found;
    }
    return 0;
}
