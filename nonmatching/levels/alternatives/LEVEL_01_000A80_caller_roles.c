/* USA LEVEL_01.REL 0x000A80. The consensus selector wins when nonzero.
 * Otherwise search records 8 through 13 for slots 1, 0, 3 and 5, in that order.
 *
 * Pinned GNU EE -O2 -G0 with gnu-ee-trial as links 208 bytes with two
 * differing words from +0x24. The early edge restores a saved register
 * instead of copying the result before the common epilogue. Reopen with
 * a shared return form that keeps the four measured saved-register roles.
 */

typedef struct {
    unsigned int slots[4];
    float value;
} Rec;

extern Rec D_0020B810[];
extern int func_0006B0(void);
extern unsigned int func_0002D8(int a);

int func_000A80(void)
{
    int r;
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
    unsigned int i;
    Rec *p;

    r = func_0006B0();
    if (r != 0)
        return r;
    a = func_0002D8(1);
    b = func_0002D8(0);
    c = func_0002D8(3);
    d = func_0002D8(5);
    for (i = 8; i < 14; i++) {
        p = &D_0020B810[i];
        if (p->slots[0] == a && p->slots[1] == b && p->slots[2] == c && p->slots[3] == d)
            goto found;
    }
    return r;
found:
    return i;
}
