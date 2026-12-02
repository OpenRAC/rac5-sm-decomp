/* LEVEL_19.REL:0x16D6E0, 148-byte body.
 * Tests the primary target and the optional secondary target before applying the first successful result.
 * pinned links 148 bytes with 1 differing words,
 * beginning at +0x28.
 * Explain the entry branch landing on the alignment word and reconcile the one-argument ABI with the accepted callers.
 */
extern int func_16D638(char *, char *);
extern void func_16D1E8(unsigned char *, unsigned char *);
extern char *func_113490(unsigned int);
extern char D_001E4210[];

int func_16D6E0(char *object)
{
    char *target = D_001E4210;
    unsigned int index;

    if (func_16D638(object, target)) {
found:
        func_16D1E8((unsigned char *)object, (unsigned char *)target);
        return 1;
    }

    for (index = 1; index < 2; index++) {
        target = func_113490(index);
        if (target != 0 && func_16D638(object, target))
            goto found;
    }
    return 0;
}
