/* LEVEL_05:0x12AA88 -- placement copy of LEVEL_01_12F110.c: placement copy of LEVEL_22_105EC0.c: decodes a two-word state pair, then returns a 2-bit field. */

int func_12A588(int *a, int *b);
extern int func_026148(int offset, unsigned char mask);

int func_12AA88(int a0, int a1)
{
    int x0;
    int x1;
    int s0;
    int s1;

    s1 = 0x47;
    x0 = a0;
    x1 = a1;
    if (func_12A588(&x0, &x1) == 0) {
        return 0;
    }
    if (x1 == 6 || x1 == 0x17) {
        s1 = 0x49;
    }
    s0 = x0;
    s0 = s0 % 4;
    s0 = s0 * 2;
    return func_026148(s1, (3 << s0) & 0xFF) >> s0;
}
