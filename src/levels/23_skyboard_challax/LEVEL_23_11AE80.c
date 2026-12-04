/* LEVEL_23:0x11AE80 -- placement copy of LEVEL_01_12A008.c: stores a transformed copy of a counted run of words. */

extern struct GDE_Sound *func_11AEE0(unsigned int signature);

void func_11AE80(int *dst, int *src, int n)
{
    if (n > 0) {
        int *d = dst;
        int *s = src;
        int c = n;

        do {
            *d++ = ((int)func_11AEE0(*s++));
            c--;
        } while (c != 0);
    }
}
