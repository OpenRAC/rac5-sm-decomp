/* LEVEL_19.REL:0x16CA50, 148-byte body.
 * Tests the primary target and the optional secondary target before applying the first successful result.
 * pinned links 148 bytes with 1 differing words,
 * beginning at +0x28.
 * Explain the entry branch landing on the alignment word before the secondary-target loop.
 */
extern int func_16BD38(char *, char *);
extern void func_16C360(char *, char *);
extern char *func_113490(unsigned int);
extern char D_001E4210[];

int func_16CA50(char *object)
{
    char *target = D_001E4210;
    unsigned int index;

    if (func_16BD38(object, target)) {
found:
        func_16C360(object, target);
        return 1;
    }

    for (index = 1; index < 2; index++) {
        target = func_113490(index);
        if (target != 0 && func_16BD38(object, target))
            goto found;
    }
    return 0;
}
