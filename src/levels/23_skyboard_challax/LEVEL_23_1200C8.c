/* LEVEL_23:0x1200C8 -- placement copy of LEVEL_03_12D438.c: decodes a two-word state pair, then returns a 2-bit field. */

int func_11FA88(int *a, int *b);
extern int func_025160(int offset, unsigned char mask);

int func_1200C8(int a0, int a1)
{
    int x0;
    int x1;
    int s1;
    int v;

    s1 = 0x48;
    x0 = a0;
    x1 = a1;
    if (func_11FA88(&x0, &x1) == 0) {
        return 0;
    }
    if (x1 == 6 || x1 == 0x17) {
        s1 = 0x4A;
    }
    v = (x0 % 4) * 2;
    return func_025160(s1, (3 << v) & 0xFF) >> v;
}
